#include "Crooked Wolf/entities/SheepSteering.h"

sf::Vector2f SheepSteering::update(const SteerInput& input, const GameContext& ctx) {
	steerInput = input;		// Сохраняем данные овцы. Дальше все функции берут их из steerInput.
	sf::Vector2f desiredDir = steerInput.desiredDir;

	// Если желаемое направление в стену, убираем эту составляющую (овца скользит вдоль стены):
	sf::Vector2f wallPush = avoidWalls(ctx.windowSize);
	if (wallPush.x != 0.f && desiredDir.x * wallPush.x < 0.f) desiredDir.x = 0.f;
	if (wallPush.y != 0.f && desiredDir.y * wallPush.y < 0.f) desiredDir.y = 0.f;

	// Нормализуем только ненулевой вектор:
	if (math::lengthVector(desiredDir) > 0.001f)
		desiredDir = math::normalizeVector(desiredDir);

	// Лучшее из 16 направлений:
	sf::Vector2f bestDir = chooseDirection(desiredDir, ctx);

	// Плавно поворачиваем к нему:
	float t = std::min(1.f, params.turnSpeed * ctx.dt);
	return math::turnToward(steerInput.currentDir, bestDir, t);
}


void SheepSteering::drawDebug(sf::RenderTarget& target) const {
	if (debugBestIndex < 0) return;	// Данные есть только у активных овец.

	const sf::Vector2f pos = steerInput.pos;
	const float radius = steerInput.radius;

	// Масштаб: сколько пикселей на одну единицу оценки.
	const float pixelsPerScore = radius * 2.f;
	// Минимальная длина, чтобы совсем плохие направления тоже было видно.
	const float minLen = radius * 0.5f;

	for (int i = 0; i < DIR_COUNT; ++i) {
		float angle = i * math::TWO_PI / DIR_COUNT;
		sf::Vector2f dir{ math::fromAngle(angle) };

		float score = debugScores[i];
		float len = std::max(minLen, std::abs(score) * pixelsPerScore);

		// Красный - выбранное, зелёный - хорошее, синий - плохое:
		sf::Color color = (score >= 0.f) ? sf::Color::Green : sf::Color(80, 120, 255);
		if (i == debugBestIndex) color = sf::Color::Red;

		// Создаём линию (два вертекса):
		sf::Vertex line[] = {
			sf::Vertex(pos, color),
			sf::Vertex(pos + dir * len, color)
		};
		target.draw(line, 2, sf::Lines);
	}

	// Белая линия: куда овца смотрит прямо сейчас.
	sf::Vertex cur[] = {
		sf::Vertex(pos, sf::Color::White),
		sf::Vertex(pos + steerInput.currentDir * (radius * 3.f), sf::Color::White)
	};
	target.draw(cur, 2, sf::Lines);
}


sf::Vector2f SheepSteering::avoidWalls(const sf::Vector2u& windowSize) const {
	sf::Vector2f pos = steerInput.pos;
	float radius = steerInput.radius;

	sf::Vector2f force{ 0.f, 0.f };	// Вектор силы (направления) от стен.
	const float margin = radius * params.wallMarginK;	// Расстояние до стен.

	if (pos.x < radius + margin)
		force.x += 1.f;

	if (pos.x > windowSize.x - radius - margin)
		force.x -= 1.f;

	if (pos.y < radius + margin)
		force.y += 1.f;

	if (pos.y > windowSize.y - radius - margin)
		force.y -= 1.f;

	return force;
}


SheepSteering::SteerView SheepSteering::makeSteerView(const GameContext& context) {
	SteerView v;
	v.lookAhead = steerInput.radius * params.lookAheadK;					// Как далеко "смотрим".
	v.wallMargin = steerInput.radius * params.wallMarginK;				// Зона неприятной близости к стене.
	v.zone = v.lookAhead + steerInput.radius * 2.f;						// Дальность, на которой учитываем других овец.

	// Сохраняем текущее положение дел на арене, чтобы потом сравнить, стало ли хуже/лучше:
	v.pos = steerInput.pos;
	v.playerDist = math::lengthVector(context.playerPosition - v.pos);		// Дистанция до игрока.
	v.wallDanger = getWallDanger(v.pos, context.windowSize, v.wallMargin);	// Текущее значение опасности от стен.
	v.isAngry = steerInput.isAngry;				// Флаг о наличии аттрибута.

	return v;
}


sf::Vector2f SheepSteering::chooseDirection(const sf::Vector2f& desired, const GameContext& context) {
	SteerView v = makeSteerView(context);

	// Показатель лучшего найденного варианта:
	float bestScore = -1e9f;							// Изначально показатель минимальный, дабы любой реальный вариант побил его.
	sf::Vector2f best = steerInput.currentDir;	// Текущее направление.
	int _bestIndex = -1;									// Для отладки: какое направление выбрано.

	// Оценка для каждого из N направлений (чтобы выбрать лучший):
	for (int i = 0; i < DIR_COUNT; ++i) {
		float angle = i * math::TWO_PI / DIR_COUNT;	// Угол i-го направления (делим круг на N равных частей).
		sf::Vector2f dir{ math::fromAngle(angle) };	// Превращаем угол в вектор направления длиной 1.

		// Точка, в которую мы попадём, если пойдём в этом направлении:
		sf::Vector2f point = v.pos + dir * v.lookAhead;

		// Подсчёт весов и штрафов для всех направлений:
		float score = 0.f;
		score += scorePlayer(dir, point, v, context);
		score += scoreWalls(point, v, context);
		score += scoreSheep(dir, v, context);
		score += math::dotProduct(dir, desired) * params.desiredWeight;
		// Инерция, чтобы не метаться между равными вариантами:
		score += math::dotProduct(dir, steerInput.currentDir) * params.inertiaWeight;
		debugScores[i] = score;		// Для отладки.

		// Сохраняем текущий лучший вариант направления:
		if (score > bestScore) {
			bestScore = score;
			best = dir;
			_bestIndex = i;			// Для отладки.
		}
	}

	debugBestIndex = _bestIndex;	// Для отладки.
	return best;
}


float SheepSteering::getWallDanger(const sf::Vector2f& point, const sf::Vector2u& windowSize, const float wallMargin) const {
	const float border = steerInput.radius + wallMargin;	// Расстояние от стены, где начинается опасная зона.
	float danger = 0.f;	// Показатель опасности.

	// Левая и правая стены:
	danger += std::max(0.f, border - point.x);
	danger += std::max(0.f, point.x - (windowSize.x - border));

	// Верхняя и нижняя стены:
	danger += std::max(0.f, border - point.y);
	danger += std::max(0.f, point.y - (windowSize.y - border));

	return danger;
}


float SheepSteering::scorePlayer(const sf::Vector2f& dir, const sf::Vector2f& point, const SteerView& v, const GameContext& ctx) {
	// Насколько это направление отдаляет от игрока (для Angry приближает):
	float gain = (math::lengthVector(ctx.playerPosition - point) - v.playerDist) / v.lookAhead;
	if (v.isAngry) gain = -gain;				// Инверсия для злой овцы.
	float score = gain * params.fleeWeight;

	// Игрок как препятствие, штраф за путь "через" него (злой овце не нужен):
	if (!v.isAngry && v.playerDist > 0.001f && v.playerDist < v.zone) {
		float facing = math::dotProduct(dir, (ctx.playerPosition - v.pos) / v.playerDist);

		// Если (>0), то игрок на пути, штрафуем (чем ближе, тем сильнее):
		if (facing > 0.f) {
			score -= facing * (1.f - v.playerDist / v.zone) * params.playerWeight;
		}
	}

	return score;
}


float SheepSteering::scoreWalls(const sf::Vector2f& point, const SteerView& v, const GameContext& ctx) {
	// Штраф только за ПРИБЛИЖЕНИЕ к стене (скольжение вдоль стены не штрафуется):
	float delta = (getWallDanger(point, ctx.windowSize, v.wallMargin) - v.wallDanger) / v.wallMargin;
	delta = std::max(delta, 0.f);		// Бонус за отход от стены ограничен.

	return -delta * params.wallWeight;
}


float SheepSteering::scoreSheep(const sf::Vector2f& dir, const SteerView& v, const GameContext& ctx) {
	float score = 0.f;

	// Штраф за других овец на этом пути:
	for (const auto& other : ctx.sheepPositions) {
		sf::Vector2f toOther = other - v.pos;
		float dist = math::lengthVector(toOther);

		// Саму себя (dist ~ 0) и слишком далёких овец пропускаем:
		if (dist < 0.001f || dist > v.zone) continue;

		float facing = math::dotProduct(dir, toOther / dist);	// 1 - овца прямо по курсу, 0 - сбоку, <0 - позади.
		// Если (>0), то овца на пути, штрафуем (чем ближе, тем сильнее):
		if (facing > 0.f) {
			score -= facing * (1.f - dist / v.zone) * params.sheepWeight;
		}
	}

	return score;
}
