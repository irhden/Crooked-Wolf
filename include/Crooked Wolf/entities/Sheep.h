#pragma once
#include <vector>
#include <string>
#include "Crooked Wolf/entities/Entity.h"
#include "Crooked Wolf/entities/SheepSteering.h"

enum class SheepType {
	Normal,
	Bell,
	Cowboy,
	Dova,
	Fall,
	Shadow
};

enum class SheepAttribute {
	Tank,		// Большая и медленная.
	Small,
	Fast,
	Angry
};

struct SheepConfig {
	float runSpeed = 285.f, panicRadiusK = 3.5f;
	float activeEndK = 2.5f;						// На каком расстоянии овца успокаивается.
	SheepType type = SheepType::Normal;
	std::vector<SheepAttribute> attributes;
	SteeringParams steering;						// Настройки для рулевого направления.
};


/*
* Базовый класс для всех овец. Именно с этим классом и работают такие системы, как:
* SheepSpawner и EntityManager. Вдобавок, этот класс используется как начальный шаблон для 
* других типов сущностей вида Sheep и для различных модификаторов овцы.
* Коротко: Этот класс позволяет сделать любой тип овцы, с различными модификаторами, при этом, 
* оставляя код спавнера и других систем рабочими.
*/
class Sheep : public Entity {
protected:
	// Основные характеристики:
	float speedRun;							 // Скорость бега.
	float panicRadius;						 // Радиус, в который если войдёт игрок, овца переходит в состояние ACTIVE.
	float activeEndK;							 // Моножитнль для расстояния, при котором овцы выходят из состояния ACTIVE.
	std::string name;							 // Имя овечки (просто для души, НИГДЕ в логике НЕ используется).
	sf::Vector2f desiredDir{ 0.f, 0.f }; // Желаемое направление для побега (но без учёта стен и других овец).

	// Сделать удобную машину состояний как в AnimationSystem {
	// Машина состояний (мб (скорее всего (наверняка)) перенести в Entity):
	enum States {
		IDLE,
		WALK,
		ACTIVE
	};

	// Для работы с состояниями (Idle/Walk):
	States state = States::IDLE;
	float stateTimer = 0.f;		// Таймер текущего состояния.
	float stateDuration = 0.f;	// Длительность текущего состояния.
	// } (всё что сверху перенести в машину состояний как в AnimationSystem).

	// Тип овцы и её модификаторы:
	SheepType type;
	std::vector<SheepAttribute> attributes;	// Вектор модификаторов, тк их может быть несколько.
	bool isAngry;										// Флаг аттрибута Angry (чтобы не проходиться по вектору Аттрибутов каждый раз).
	SheepSteering steering;							// Рулевое управление: выбирает направление бега.


protected:
	// Логика передвижения в состоянии Walk:
	void walkMove(const float dt);

	// Логика передвижения в состоянии Run:
	void runMove(const float dt);

	// Проверка радиуса, ближайщей территории:
	void checkRadius(const sf::Vector2f& playerPosition, const float playerRadius);

	// Установка состояния Idle:
	void setIdle();

	// Установка состояния Walk и выбор случайного направления для перемещения:
	void setRandomWalk();

	// Возвращает текущий тип класса из списка Type в Entity:
	EntityType getEntityType() const override;

	// Случайно выбирает имя для овцы из списка:
	static std::string randomName();

	// Обновление каждый кадр в состоянии активности:
	virtual void updateActive(const GameContext& context) = 0;

	// Проверка на наличие указанного аттрибута:
	bool hasAttribute(SheepAttribute attribute) const;
	
	// Логика поведения в состоянии IDLE:
	void updateIdle();

	// Логика поведения в состоянии WALK:
	void updateWalk(const float dt);

	// Проверяет окончание состояния ACTIVE:
	void checkActiveEnd(const GameContext& context);

	// Собирает данные овцы для рулевого:
	SteerInput makeSteerInput() const;


public:
	Sheep(sf::Vector2f position, const EntityConfig& cfg, const AnimationConfig& animation, const SheepConfig& cfgSheep);

	// Обновление объекта каждый кадр:
	void update(const GameContext& context) override;

	// Обработка столкновений:
	void onCollision(Entity& other) override;

	// Отработка события после смерти:
//	virtual void onDeath();

	// Возвращает имя текущей овцы. Необходима для овцы редкого класса (с именем dova), а также для парочки пасхалок. Смысловой нагрузки никакой не имеет.
	std::string getName() const;

	// Возвращает тип овцы,
	SheepType getSheepType() const;

	// Проверяет состояние овцы на Active:
	bool hasActiveState() const;

	// Отображает коллизию и радиус паники:
	void _drawDebug(sf::RenderTarget& target) const override;
};
