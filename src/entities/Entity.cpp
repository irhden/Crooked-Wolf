#include "Crooked Wolf/entities/Entity.h"
#include <cmath>		// Для std::sqrt().
#include <algorithm>	// Для std::min() и std::max().
#include <iostream>  // Для отладки и вывода в консоль.


float Entity::lengthDirection(sf::Vector2f v) { return std::sqrt(v.x * v.x + v.y * v.y); }


sf::Vector2f Entity::normalizeDirection(sf::Vector2f v) {
	float length = lengthDirection(v);
	// Нормализуем вектор только, когда есть движение:
	if (length == 0) return { 0.f, 0.f };
	return v / length;
}


void Entity::setPosition(const sf::Vector2f position) {
	collider.setPosition(position);
	sprite.setPosition(position);
}


void Entity::move(sf::Vector2f offset) {
	collider.move(offset);
	sprite.move(offset);
}


float Entity::getColliderRadius() const { return collider.getRadius(); }


void Entity::_renderCollider(sf::RenderWindow& window) const {
	//// Отрисовка коллайдера:
	sf::CircleShape circle;
	circle.setRadius(collider.getRadius());

	circle.setFillColor(sf::Color::Transparent);
	circle.setOutlineColor(sf::Color::Blue);
	circle.setOutlineThickness(1.0f);

	sf::Vector2f characterCenter = sprite.getPosition();
	circle.setPosition(characterCenter.x - collider.getRadius(), characterCenter.y - collider.getRadius());

	window.draw(circle);
}


void Entity::_renderRadius(sf::RenderWindow& window) const {
	// Отрисовка радиуса (паники * 3,5):
	float panicRadius = collider.getRadius() * 3.5f;
	sf::CircleShape circle;
	circle.setRadius(panicRadius);

	circle.setFillColor(sf::Color::Transparent);
	circle.setOutlineColor(sf::Color::Red);
	circle.setOutlineThickness(1.0f);

	sf::Vector2f characterCenter = sprite.getPosition();
	circle.setPosition(characterCenter.x - panicRadius, characterCenter.y - panicRadius);

	window.draw(circle);
}


void Entity::updateSpriteScale() {
	// Получаем размер текущей текстуры:
	sf::FloatRect bounds = sprite.getLocalBounds();			

	// Берём меньшую сторону текстуры (она будет соответствовать visualSize):
	float minSize = std::min(bounds.width, bounds.height);

	// Рассчитываем базоый масштаб (без искажения пропорций).
	float scale = visualSize / minSize;
	baseSpriteScale = sf::Vector2f(scale, scale);

	// Центрируем спрайт относительно текущей текстуры:
	sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);

	std::cout
		<< "Texture: " << bounds.width << " x " << bounds.height
		<< " | visualSize: " << visualSize
		<< " | scale: " << scale << "\n";
}


void Entity::updateCollider() {
	// Получаем размер текущей текстуры:
	sf::FloatRect bounds = sprite.getLocalBounds();

	// Получаем итоговый масштаб спрайта (здесь уже учитывается: visualSize, эффекты анимации, направление):
	sf::Vector2f scale = sprite.getScale();


	// Получаем реальный размер спрайта в игровом мире (abs нужен потому, что direction может быть -1):
	float worldWidth = bounds.width * std::abs(scale.x);
	float worldHeight = bounds.height * std::abs(scale.y);

	// Берём большую сторону спрайта и превращаем её в диаметр коллайдера:
	float radius = std::max(worldWidth, worldHeight) / 2.f;

	// Немного уменьшаем радиус коллайдера:
	radius *= 0.9f;

	// Задаём радиус коллайдера и центрируем его:
	collider.setRadius(radius);
	collider.setOrigin(radius, radius);
}


void Entity::updateSpriteTransform() {
	// Получаем дополнительный масштаб от текущей анимации:
	float animationScale = animation.getAnimationScale();

	// Получаем направление:
	float direction = animation.getDirection();

	// Применяем итоговый масштаб:
	// baseSpriteScale отвечает за настоящий размер Entity.
	// animationScale отвечает за эффекты анимации.
	// direction зеркально отражает спрайт по X.
	sprite.setScale(baseSpriteScale.x * direction * animationScale, baseSpriteScale.y * animationScale);
}


void Entity::updateDamageFlash(float dt) {
	if (damageFlashTimer <= 0.f)
		return;

	damageFlashTimer -= dt;

	if (damageFlashTimer <= 0.f) {
		damageFlashTimer = 0.f;
		sprite.setColor(normalColor);
	}
}


void Entity::updateAnimationState() {
	// Если существо мёртвое всегда ставим состояние Death:
	if (!isAlive()) {
		animation.setState(AnimationState::Death);
		return;
	}

	// Если существо запросило атаку, переключаемся в Attack:
	if (attackRequested) {
		animation.setState(AnimationState::Attack);
		attackRequested = false;			// Запрос обработан.
		return;
	}

	// Если сущетсов движется, используем Move:
	if (direction.x != 0.f || direction.y != 0.f) {
		if (animation.setState(AnimationState::Move)) {
			// Текстура изменилась, поэтому нужно пересчитать базовый масштаб под новую текстуру:
			updateSpriteScale();
		}
		return;
	}

	// Если движения нет, то Idle:
	if (animation.setState(AnimationState::Idle)) {
		updateSpriteScale();				// Текстура изменилась.
	}
}


void Entity::updateAnimationTransform() {
	updateSpriteTransform();
	// Collider должен соответствовать итоговому размеру спрайта.
	updateCollider();
}


void Entity::takeDamage(float valDamage) {
	health -= valDamage;

	damageFlashTimer = damageFlashDuration;
	sprite.setColor(sf::Color::Red);

	if (health <= 0.f)
		alive = false;
}


Entity::Entity(const sf::Vector2f position, const EntityConfig& cfg, const AnimationConfig& animation) 
	: animation(sprite, animation) {
	// Установка начальной текстуры для объекта:
	sprite.setTexture(*animation.idleTexture);

	// Настройка характеристик для персонажа:
	damage = cfg.damage;
	maxHealth = cfg.maxHealth;
	health = maxHealth;
	speed = cfg.speed;
	visualSize = cfg.visualSize;

	// Рассчитываем размер спрайта и его коллайдера:
	updateSpriteScale();			// Рассчитываем размер спрайта.
	updateSpriteTransform();	// Применяем масштабирование.
	updateCollider();				// Рассчитываем размер коллайдера.
	setPosition(position);	// Здаём начальнюу позицию для спрайта и коллайдера.
	
	//float scale = visualSize / std::min(
	//	(float)texture.getSize().x,
	//	(float)texture.getSize().y
	//);
	//sprite.setScale(scale, scale);
	//
	// Центрируем спрайт:
	//sf::FloatRect bounds = sprite.getLocalBounds();
	//sprite.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
	//
	// Вычисляем реальный размер спрайта после масштабирования (для коллайдера):
	//float worldWidth = bounds.width * scale;
	//float worldHeight = bounds.height * scale;
	//
	// Вычисляем радиус для коллайдера и берём большую сторону, чтобы покрыть объект по максимуму:
	//float radius = std::max(worldWidth, worldHeight);
	//radius /= 2;
	//
	// Немного уменьшаем радиус, чтобы избавиться от пустого пространства у коллизии:
	//radius *= 0.9f;
	//
	// Задаём значения для коллайдера:
	//collider.setRadius(radius);
	//collider.setOrigin(radius, radius);
}


void Entity::render(sf::RenderWindow& window) const{
	window.draw(sprite);

/////// Debug render:
	//_renderCollider(window);
	//_renderRadius(window);
}


void Entity::clampToBounds(sf::Vector2u windowSize) {
	// Получаем текущую позицию центра объекта через его коллизию:
	sf::Vector2f pos = collider.getPosition();
	
	// Получаем радиус (размер) объекта. Это нужно чтобы половина объекта не выходила за границу экрана.
	float r = collider.getRadius();

	// Слева центр не может быть ближе к краю, чем радиус,
	// иначе часть объекта выйдет за границу окна.
	if (pos.x < r) pos.x = r;


	// Справа учитываем радиус, чтобы край объекта не вышел за окно.
	if (pos.x > windowSize.x - r) pos.x = windowSize.x - r;

	// Сверху центр не может быть ближе к краю, чем радиус,
	// иначе верхняя часть объекта выйдет за границу.
	if (pos.y < r) pos.y = r;

	// Снизу оставляем место для радиуса, чтобы круг не вышел за окно.
	if (pos.y > windowSize.y - r) pos.y = windowSize.y - r;

	setPosition(pos);	// Устанавливаем (передвигаем на) правильную позицию для объекта.
}


sf::FloatRect Entity::getBounds() const {	return collider.getGlobalBounds();	}


float Entity::getMaxHealth() const { return maxHealth; }


float Entity::getHealth() const { return health; }


sf::Vector2f Entity::getPosition() const {	return collider.getPosition();	}


bool Entity::isAlive() const { return alive; }


bool Entity::isColliding(const Entity& other) const {
	// Возвращает true - если прямоугольники (коллизии) пересекаются у объектов:
	return getBounds().intersects(other.getBounds());	
}
