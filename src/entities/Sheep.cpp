#include "Crooked Wolf/entities/Sheep.h"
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
	updateDamageFlash(context.dt);

	// Выбираем текущую анимацию:
	updateAnimationState();

	// Обновляем саму AnimationSystem:
	animation.setDirection(direction.x);
	animation.update(context.dt);

	// Применяем итоговый размер и collider:
	updateAnimationTransform();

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
