#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <vector>
#include "Crooked Wolf/core/GameContext.h"
#include "Crooked Wolf/core/MathUtils.h"

// Все настройки поведения овцы. Крутить числа нужно только здесь.
// Можно адаптировать под разный тип/атрибут овцы.
struct SteeringParams {
	float lookAheadK = 4.f;			// Дальность взгляда = radius * K.
	float wallMarginK = 1.f;		// Ширина зоны у стены = radius * K.
	float fleeWeight = 1.f;			// Убегать от игрока.
	float desiredWeight = 0.3f;	// Идти, куда "хочет".
	float wallWeight = 3.f;			// Не приближаться к стене.
	float playerWeight = 3.f;		// Не идти сквозь игрока.
	float sheepWeight = 3.f;		// Не идти сквозь других овец.
	float inertiaWeight = 0.5f;	// Не менять курс без причины.
	float turnSpeed = 8.f;			// Скорость поворота.
};


// Текущие данные об овце, это всё что рулевому нужно знать об овце:
struct SteerInput {
	sf::Vector2f pos;
	sf::Vector2f currentDir;
	sf::Vector2f desiredDir;
	float radius;
	bool isAngry;
};


class SheepSteering {
public:
	explicit SheepSteering(const SteeringParams& p) : params(p) {}
	
	/// <summary>
	/// Обновляет направление движения овцы.
	/// Корректирует желаемое направление с учётом стен,
	/// выбирает наилучший курс через chooseDirection() и плавно поворачивает овцу к нему.
	/// Является точкой входа системы "рулевого" управления.
	/// </summary>
	/// <param name="input">Данные овцы.</param>
	/// <param name="ctx">Текущие данные кадра.</param>
	/// <returns>Возвращает новое (уже сглаженное) направление движения.</returns>
	sf::Vector2f update(const SteerInput& input, const GameContext& ctx);

	// Отображает 16 направлений для выбора пути. Длина линии - оценка, красная - выбранное, белая - текущий курс.
	void drawDebug(sf::RenderTarget& target) const;

private:
	SteeringParams params;
	SteerInput steerInput;
	static constexpr int DIR_COUNT = 16;		// Количество направлений (как ray-casting).

	// Снимок овцы на текущий кадр (считается один раз в chooseDirection).
	struct SteerView {
		sf::Vector2f pos;
		float lookAhead, wallMargin, zone;		// Дальность взгляда, зона стены, зона внимания.
		float playerDist, wallDanger;				// Текущие расстояние до игрока и опасность стен.
		bool isAngry;
	};


	/// [Отладка] данные последнего выбора направления:
	float debugScores[DIR_COUNT] = {};			// Оценка каждого направления.
	int debugBestIndex = -1;						// Индекс выбранного направления.

	// Логика избегания стен:
	sf::Vector2f avoidWalls(const sf::Vector2u& windowSize) const;

	// Создаёт текущий снимок параметров овцы:
	SteerView makeSteerView(const GameContext& context);

	// Система выбора наилучшего направления движения:
	sf::Vector2f chooseDirection(const sf::Vector2f& desired, const GameContext& context);

	/// <summary>
	/// Вычисляет уровень опасности точки с точки зрения близости к стенам.
	/// Используется в chooseDirection() для сравнения вариантов движения.
	/// </summary>
	/// <param name="point">Проверяемая точка.</param>
	/// <param name="windowSize">Размеры игровой арены.</param>
	/// <param name="wallMargin">Дополнительный запас от стены.</param>
	/// <returns>0, если точка вне опасной зоны. Чем глубже точка в зоне стены, тем больше значение.
	/// В углах значения от двух стен суммируются.</returns>
	float getWallDanger(const sf::Vector2f& point, const sf::Vector2u& windowSize, const float wallMargin) const;

	/// <summary>
	/// Оценка направления по игроку. Обычная овца получает бонус за направление, которое увеличивает
	/// расстояние до игрока, и штраф за направление, ведущее прямо на него (игрок как препятствие).
	/// Для овцы с атрибутом Angry бонус инвертируется (приближение к игроку выгодно), а штраф не применяется.
	/// </summary>
	/// <param name="dir">Единичный вектор оцениваемого направления.</param>
	/// <param name="point">Точка, в которую овца попадёт, пройдя lookAhead в этом направлении.</param>
	/// <param name="v">Снимок овцы на текущий кадр: позиция, дальность взгляда, зона внимания, расстояние до игрока, флаг angry.</param>
	/// <param name="ctx">Данные кадра, нужна позиция игрока (playerPosition).</param>
	/// <returns>Чем больше значение, тем лучше направление. Штраф даёт отрицательную часть оценки.</returns>
	float scorePlayer(const sf::Vector2f& dir, const sf::Vector2f& point, const SteerView& v, const GameContext& ctx);

	/// <summary>
	/// Оценка направления по стенам. Штрафует только за приближение к стене:
	/// если в целевой точке опасность от стен больше, чем сейчас. Движение вдоль стены или от неё не штрафуется.
	/// </summary>
	/// <param name="point">Точка, в которую овца попадёт, пройдя lookAhead в оцениваемом направлении.</param>
	/// <param name="v">Снимок овцы на текущий кадр: нужны wallMargin (ширина опасной зоны) и wallDanger (текущая опасность).</param>
	/// <param name="ctx">Данные кадра, нужен размер арены (windowSize).</param>
	/// <returns>0, если направление не приближает к стене, иначе отрицательное значение (чем ближе к стене, тем меньше).</returns>
	float scoreWalls(const sf::Vector2f& point, const SteerView& v, const GameContext& ctx);

	/// <summary>
	/// Оценка по другим овцам. Штраф за направление, ведущее на близкую овцу:
	/// чем ближе овца и чем точнее направление смотрит на неё, тем больше штраф.
	/// Овцы дальше зоны внимания и сама овца (расстояние около 0) пропускаются.
	/// </summary>
	/// <param name="dir">Единичный вектор оцениваемого направления.</param>
	/// <param name="v">Снимок овцы на текущий кадр: нужны позиция (pos) и зона внимания (zone).</param>
	/// <param name="ctx">Данные кадра, нужен список позиций овец (sheepPositions).</param>
	/// <returns>0, если на пути нет овец, иначе отрицательное значение, суммарный штраф по всем овцам на пути.</returns>
	float scoreSheep(const sf::Vector2f& dir, const SteerView& v, const GameContext& ctx);
};
