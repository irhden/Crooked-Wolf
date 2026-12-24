#include "Crooked Wolf/entities/Sheep.h"
#include <algorithm>
#include <cmath>
#include <string>
#include <iostream>		// для отладки


void Sheep::walkMove(const float dt) {
	move(direction * speed * dt);
}


void Sheep::runMove(const float dt){
	move(direction * speedRun * dt);
}


void Sheep::checkRadius(const sf::Vector2f& playerPosition, const float playerRadius) {
	// Вектор от овцы к игроку:
	sf::Vector2f toPlayer = playerPosition - collider.getPosition();
	float dist = math::lengthVector(toPlayer);

	// Если игрок далеко, то завершаем функцию:
	if (dist > panicRadius + playerRadius)
		return;

	state = ACTIVE;	// Переключаем состояние.
	
	// Если овца имеет атрибут Angry, то бежим за Игроком:
	if (isAngry) {
		desiredDir = math::normalizeVector(toPlayer);
	}
	else {
		// Иначе убегаем В ПРОТИВОПОЛОЖНУЮ сторону:
		desiredDir = math::normalizeVector(-toPlayer);
	}
}


void Sheep::onCollision(Entity& other) {
	// Вектор от центра другой сущности к центру овцы. Задаёт направление выталкивания:
	sf::Vector2f delta = collider.getPosition() - other.getPosition();
	float dist = math::lengthVector(delta);	// Расстояние между центрами коллайдеров 

	// Минимальное Расстояние без пересечения:
	float minDist = collider.getRadius() + other.getColliderRadius();
	if (dist >= minDist) return;	// Не пересекаются.

	sf::Vector2f n = sf::Vector2f{ 1.f, 0.f };	// Направление по умолчанию.
	// Если центры совпали, направление выбираем произвольно:
	if (dist > 0.001f) {
		n = delta / dist;
	}
	float overlap = minDist - dist;	// Глубина пересечения.

	// Овца с овцой делят выталкивание пополам, остальных выталкиваем полностью:
	float share = 1.f;
	if (other.getEntityType() == EntityType::Sheep)
		share = 0.5f;

	move(n * (overlap * share));	// Сдвигаем овцу вдоль направления на её долю пересечения.
}


void Sheep::setIdle() {
	stateDuration = 0.5f + (rand() % 150) / 100.f; // 0.5–2 сек
	stateTimer = 0.f;
	state = States::IDLE;
}


void Sheep::setRandomWalk() {
//	direction = {
//		static_cast<float>(rand() % 200 - 100),
//		static_cast<float>(rand() % 200 - 100)
//	};
//	direction = math::normalizeVector(direction);

	float angle = (rand() % 6283) / 1000.f;	// Случайный угол, чтобы движения были более разнообразными.
	direction = {math::fromAngle(angle)};		// Превращаем угол в вектор.

	// случайная длительность движения
	stateDuration = 1.f + (rand() % 200) / 100.f; // 1–3 сек
	stateTimer = 0.f;

	state = WALK;
}


EntityType Sheep::getEntityType() const {
	return EntityType::Sheep;
}


std::string Sheep::randomName() {
	static const std::string names[16] = {
		"opal", "myla", "weyt", "ipoz",
		"udol", "wufl", "pyls", "kvaj",
		"infl", "mrek", "asgl", "jehl",
		"mizn", "wasu", "dery", "dova"
	};

	// Возвращаем любое другое имя кроме дова:
	return names[rand() % 15];
}


bool Sheep::hasAttribute(SheepAttribute attribute) const {
	for (const auto& attr : attributes) {
		if (attr == attribute) {
			return true;
		}
	}

	return false;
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
	float dist = math::lengthVector(context.playerPosition - collider.getPosition());

	// Eсли игрок далеко, возвращаемся в обычное поведение:
	if (dist > panicRadius * activeEndK)
		setIdle();
}


SteerInput Sheep::makeSteerInput() const {
	// Порядок как в SteerInput: pos, currentDir, desired, radius, isAngry.
	return { collider.getPosition(), direction, desiredDir, collider.getRadius(), isAngry };
}


bool Sheep::hasActiveState() const {	return (state == States::ACTIVE);	}


void Sheep::_drawDebug(sf::RenderTarget& target) const {
	Entity::_drawDebug(target);
	_drawDebugCircle(target, panicRadius, sf::Color::Red);		// Отрисовка радиуса паники.

	// Линии выбора направления (данные есть только у активных овец):
	if (hasActiveState())
		steering.drawDebug(target);
}


Sheep::Sheep(const sf::Vector2f position, const EntityConfig& cfg, const AnimationConfig& animation, const SheepConfig& cfgSheep)
	: Entity(position, cfg, animation), steering(cfgSheep.steering)
{
	panicRadius = collider.getRadius() * cfgSheep.panicRadiusK;
	activeEndK = cfgSheep.activeEndK;
	speedRun = cfgSheep.runSpeed;
	type = cfgSheep.type;
	attributes = cfgSheep.attributes;
	isAngry = hasAttribute(SheepAttribute::Angry);
	name = randomName();

	setIdle();
}


std::string Sheep::getName() const { return name; }


void Sheep::update(const GameContext& context) {	
	checkRadius(context.playerPosition, context.playerRadius);
	updateAnimation(context.dt);		// Логика анимаций и изменение масштаба спрайта под них.

	stateTimer += context.dt;
	switch (state) {
	case Sheep::IDLE:
		updateIdle();
		break;
	case Sheep::WALK:
		updateWalk(context.dt);
		break;
	case Sheep::ACTIVE:
		direction = steering.update(makeSteerInput(), context);	// Обновляем направление.
		updateActive(context);		// Индивидуальное поведение у различных типов овец.
		checkActiveEnd(context);
		break;
	}
}


SheepType Sheep::getSheepType() const { return type; }
