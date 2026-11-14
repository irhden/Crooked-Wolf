#include "Crooked Wolf/entities/Sheep.h"
//#include <algorithm>
#include <iostream>		// для отладки

void Sheep::walkMove(const float dt) {
	move(direction * speed * dt);
}


void Sheep::runMove(const float dt){
	move(direction * speedRun * dt);
}


void Sheep::checkRadius(const sf::Vector2f& playerPosition, const float playerRadius) {
	// вектор от овцы к игроку
	sf::Vector2f toPlayer = playerPosition - collider.getPosition();
	float dist = lengthDirection(toPlayer);
	float sheepRadius = collider.getRadius();

	if (dist <= panicRadius + playerRadius) {
		state = ACTIVE;
		// Если овца имеет атрибут Angry, то бежим за Игроком:
		if (hasAttribute(SheepAttribute::Angry)) {
			direction = normalizeDirection(toPlayer);
		}
		else { // Иначе убегаем В ПРОТИВОПОЛОЖНУЮ сторону:
			direction = normalizeDirection(-toPlayer);
		}
	}
}


void Sheep::onCollision(Entity& other){
	// простое отталкивание
	sf::Vector2f dir = collider.getPosition() - other.getPosition();
	dir = normalizeDirection(dir);
	move(dir * 1.f); // сила отталкивания
}


void Sheep::setIdle() {
	stateDuration = 0.5f + (rand() % 150) / 100.f; // 0.5–2 сек
	stateTimer = 0.f;
	state = States::IDLE;
}


void Sheep::setRandomWalk() {
	direction = {
		static_cast<float>(rand() % 200 - 100),
		static_cast<float>(rand() % 200 - 100)
	};

	direction = normalizeDirection(direction);

	// случайная длительность движения
	stateDuration = 1.f + (rand() % 200) / 100.f; // 1–3 сек
	stateTimer = 0.f;

	state = WALK;
}


EntityType Sheep::getEntityType() const {
	return EntityType::Sheep;
}


bool Sheep::hasAttribute(SheepAttribute attribute) const {
	for (const auto& attr : attributes) {
		if (attr == attribute) {
			return true;
		}
	}

	return false;
}


sf::Vector2f Sheep::chooseDirection(const sf::Vector2f& desired, const GameContext& context) {
	constexpr int   N = 16;
	constexpr float TWO_PI = 6.2831853f;
//	const float radius = collider.getRadius();
	const float lookAhead = panicRadius * 4.f;      // как далеко «смотрим»
	const float wallMargin = panicRadius * 3.f;
	const sf::Vector2f pos = collider.getPosition();

	auto dot = [](sf::Vector2f a, sf::Vector2f b) { return a.x * b.x + a.y * b.y; };

	float bestScore = -1e9f;
	sf::Vector2f best = direction;

	for (int i = 0; i < N; ++i) {
		float a = i * TWO_PI / N;
		sf::Vector2f dir{ std::cos(a), std::sin(a) };

		// 1) Хотим идти туда, куда нужно (-1..1)
		float score = dot(dir, desired);

		// 2) Штраф за стены: смотрим, куда бы мы попали через lookAhead
		sf::Vector2f p = pos + dir * lookAhead;
		float danger = 0.f;
		danger += std::max(0.f, (panicRadius + wallMargin) - p.x);
		danger += std::max(0.f, p.x - (context.windowSize.x - panicRadius - wallMargin));
		danger += std::max(0.f, (panicRadius + wallMargin) - p.y);
		danger += std::max(0.f, p.y - (context.windowSize.y - panicRadius - wallMargin));
		score -= (danger / wallMargin) * 2.f;

		// 3) Штраф за других овец на этом пути
		for (const auto& other : context.sheepPositions) {
			sf::Vector2f to = other - pos;
			float d = lengthDirection(to);
			if (d < 0.001f || d > lookAhead + panicRadius * 2.f) continue;
			float facing = dot(dir, to / d);                 // >0 — овца на пути
			if (facing > 0.f)
				score -= facing * (1.f - d / (lookAhead + panicRadius * 2.f)) * 1.5f;
		}

		// 4) Инерция: не метаться между равными вариантами
		score += dot(dir, direction) * 0.3f;

		if (score > bestScore) { bestScore = score; best = dir; }
	}
	return best;
}


void Sheep::updateIdle() {
	if (stateTimer >= stateDuration)
		setRandomWalk();
}


void Sheep::updateWalk(const float dt) {
	walkMove(dt);
	if (stateTimer >= stateDuration)
		setIdle();
}


void Sheep::checkActiveEnd(const GameContext& context) {
	// Получаем растояние до игрока:
	float dist = lengthDirection(context.playerPosition - collider.getPosition());
	float marginRadius = 2.5f;

	// Eсли игрок далеко, возвращаемся в обычное поведение:
	if (dist > panicRadius * marginRadius)
		setIdle();
}


bool Sheep::hasActiveState() const {	return (state == States::ACTIVE);	}


Sheep::Sheep(const sf::Vector2f position, const EntityConfig& cfg, const AnimationConfig& animation, const SheepConfig& cfgSheep)
	: Entity(position, cfg, animation) {

	panicRadius = collider.getRadius() * cfgSheep.panicRadius;
	speedRun = cfgSheep.runSpeed;
	type = cfgSheep.type;
	attributes = cfgSheep.attributes;
	
	name = getName();
	setIdle();
}


std::string Sheep::getName() {
	static const std::string names[16] = {
		"opal", "myla", "weyt", "ipoz",
		"udol", "wufl", "pyls", "kvaj",
		"infl", "mrek", "asgl", "jehl",
		"mizn", "wasu", "dery", "dova"
	};

	// Возвращаем любое другое имя кроме дова:
	return names[rand() % 15];
}


void Sheep::update(const GameContext& context) {	
	checkRadius(context.playerPosition, context.playerRadius);

	// Работа логики анимации и изменение масштаба спрайта под них:
	updateAnimation(context.dt);

	stateTimer += context.dt;
	switch (state) {
	case Sheep::IDLE:
		updateIdle();
		break;
	case Sheep::WALK:
		updateWalk(context.dt);
		break;
	case Sheep::ACTIVE:
		updateActive(context);
		checkActiveEnd(context);
		break;
	}
}


SheepType Sheep::getSheepType() { return type; }


sf::Vector2f Sheep::avoidWalls(const sf::Vector2u& windowSize) {
	sf::Vector2f force{ 0.f, 0.f };

	sf::Vector2f pos = getPosition();
	float radius = getColliderRadius();

	const float margin = 10.f;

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
