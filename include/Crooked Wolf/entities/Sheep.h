#pragma once
#include "Crooked Wolf/entities/Entity.h"
#include <vector>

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
	float runSpeed = 285.f, panicRadius = 3.5f;

	SheepType type = SheepType::Normal;
	std::vector<SheepAttribute> attributes;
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
	float speedRun, panicRadius;
	std::string name;				// Имя овечки (просто для души, НИГДЕ в логике НЕ используется).

	// Сделать удобную машину состояний как в AnimationSystem {
	// Машина состояний:
	enum States {
		IDLE,
		WALK,
		ACTIVE
	};

	// Для работы с состояниями (Idle/Walk):
	States state = States::IDLE;
	float stateTimer = 0.f;		// Таймер текущего состояния.
	float stateDuration = 0.f;	// Длительность текущего состояния.
	// }

	// Тип овцы и её модификаторы:
	SheepType type;
	std::vector<SheepAttribute> attributes;	// Вектор модификаторов, тк их может быть несколько.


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

	// Обновление каждый кадр в состоянии активности:
	virtual void updateActive(const GameContext& context) = 0;

	// Проверка на наличие указанного аттрибута:
	bool hasAttribute(SheepAttribute attribute) const;

	// Логика избегания стен:
	sf::Vector2f avoidWalls(const sf::Vector2u& windowSize);

	// Система выбора наилучшего направления движения:
	sf::Vector2f chooseDirection(const sf::Vector2f& desired, const GameContext& context);
	
	void updateIdle();

	void updateWalk(const float dt);

	void checkActiveEnd(const GameContext& context);


public:
	Sheep(sf::Vector2f position, const EntityConfig& cfg, const AnimationConfig& animation, const SheepConfig& cfgSheep);

	// Обновление объекта каждый кадр:
	void update(const GameContext& context) override;

	// Обработка столкновений:
	void onCollision(Entity& other) override;

	// Отработка события после смерти:
//	virtual void onDeath();

	// Возвращает имя текущей овцы. Необходима для овцы редкого класса (с именем dova), а также для парочки пасхалок. Смысловой нагрузки никакой не имеет.
	std::string getName();

	// Возвращает тип овцы,
	SheepType getSheepType();

	bool hasActiveState() const;
};
