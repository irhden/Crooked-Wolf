#pragma once
#include <SFML/Graphics.hpp>
#include "Crooked Wolf/core/GameContext.h"
#include "Crooked Wolf/systems/AnimationSystem.h"

/*
* Базовый класс для всех сущностей в игре, хранит в себе самые важные функции и параметры,
* без которых ни одна сущность не выживет.
*/

enum class EntityType {
	Player,
	Sheep
};


// Конфиг для создания сущности, он нужен Только для создания объекта и передачи параметров в конструктор класса:
// Он НЕ заменяет актуальные параметры объекта, за них отвечают соответствующие поля класса.
struct EntityConfig {
	float maxHealth = 100.f, speed = 100.f, damage = 10.f;
	float visualSize = 200.f;
};


class Entity {
protected:
	sf::CircleShape collider;					// Для обработки коллизии.
	sf::Sprite sprite;
	sf::Vector2f baseSpriteScale;				// Базовый масштаб текущей текстуры.
	sf::Vector2f direction = { 0.f, 0.f };	// Направление движения.
	AnimationSystem animation;					// Для Анимаций.

	// Характеристики:
	float health, maxHealth, speed, damage;
	float visualSize;						// Визуальный размер в игре (для масштабирования текстур).
	bool alive = true;					// Состояние живучести.
	bool attackRequested = false;		// Состояние атаки.
	

protected:
	// Вычисляет длину (модуль) вектора:
	static float lengthDirection(sf::Vector2f v);

	// Нормализация вектора, чтобы скорость по диагонали не была больше:
	static sf::Vector2f normalizeDirection(sf::Vector2f v);

	// Устанавливает позицию для коллизии и спрайта:
	void setPosition(const sf::Vector2f position);

	// Перемещает позицию для коллизии и спрайта:
	void move(sf::Vector2f offset);

	// Пересчитывает базовый масштаб под текущую текстуру:
	void updateSpriteScale();

	// Пересчитывает collider под текущий итоговый размер спрайта:
	void updateCollider();

	// Применяет итоговый масштаб (базовый размер * масштаб анимации * направление):
	void updateSpriteTransform();

	// Выбирает состояние анимации:
	void updateAnimationState();

	// Обновляет состояние анимации, положение, масштаб и collider спрайта:
	void updateAnimation(float dt);

private:
	void _renderCollider(sf::RenderWindow& window) const;
	void _renderRadius(sf::RenderWindow& window) const;


public:
	/// <summary>
	/// Конструктор существ.
	/// </summary>
	/// <param name="texture">Текстура для сущности.</param>
	/// <param name="position">Позиция появления сущности.</param>
	/// <param name="visualSize"> Желаемый размер объекта в игре.</param>
	Entity(const sf::Vector2f position, const EntityConfig& cfg, const AnimationConfig& animation);

	virtual void update(const GameContext& context) = 0;

	// Отрисовка спрайта:
	void render(sf::RenderWindow& window) const;

	// Контроль границ уровня (потом поменять параметр windowSize):
	void clampToBounds(sf::Vector2u windowSize);

	// Даёт позицию сущности:
	sf::Vector2f getPosition() const;

	// Предоставляет прямоугольник для коллизии (по размеру объекта):
	sf::FloatRect getBounds() const;

	// Предоставляет радиус коллизии:
	float getColliderRadius() const;

	// Проверка на столкновение:
	bool isColliding(const Entity& other) const;

	// Обработка столкновений:
	virtual void onCollision(Entity& other) = 0;

	// Возвращает текущий тип класса из списка EntityType в Entity:
	virtual EntityType getEntityType() const = 0;

	// Получение урона:
	void takeDamage(float valDamage);

	// Проверяет состояние объекта, если он жив - то возрващает true:
	bool isAlive() const;

	// Возвращает текущее здоровье:
	float getHealth() const;

	// Возвращает максимальное здоровье:
	float getMaxHealth() const;
};
