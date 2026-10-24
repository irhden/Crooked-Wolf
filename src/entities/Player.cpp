#include "Crooked Wolf/entities/Player.h"
#include <iostream>

void Player::satietyUpdate(const float dt) {
   if (satiety <= 0) {
      satiety = 0;   // Чтобы в UI не было отрицательного значения.
      health -= dt;

      if (health <= 0) {
         alive = false;
         health = 0.f;  // Чтобы в UI не было отрицательного значения.
      }
      return;
   }

   satiety -= (dt * 0.8f);    // Умножение на 0.Nf нужно чтобы Сытость не убывала слишком быстро.

   // (ОТЛАДКА) Для проверки экрана смерти:
   //satiety -= 80;
   //health -= 95;
}


void Player::heal(const float amount){
   satiety += amount;
   if (satiety > maxSatiety)
      satiety = maxSatiety;
}


Player::Player(const sf::Vector2f position, const EntityConfig& cfg, const AnimationConfig& animation) : Entity(position, cfg, animation) {
   // Характеристики:
   maxSatiety = 50.f;
   satiety = maxSatiety;
}


EntityType Player::getEntityType() const { return EntityType::Player; }


void Player::attack(Entity& target) {
   if (attackTimer >= attackDelay) {
      target.takeDamage(damage);  // Овца получает урон.
      attackTimer = 0.f;         // Обнуляем таймер для возможности атаки.
   }
}


void Player::update(const GameContext& context) {
   // Обновляем визуальный эффект получения урона:
   updateDamageFlash(context.dt);

   // Выбираем текущую анимацию:
   updateAnimationState();

   // Обновляем саму AnimationSystem:
   animation.setDirection(direction.x);
   animation.update(context.dt);

   // Применяем итоговый размер и collider:
   updateAnimationTransform();

   // Обновляем игровой таймер атаки:
   attackTimer += context.dt;

   // Применение движения с учётом скорости и времени кадра:
   move(direction * speed * context.dt);

   // Уменьшаем сытость:
   satietyUpdate(context.dt);
}


void Player::onCollision(Entity& other){
   // Если столкнулись с овцой:
   if (other.getEntityType() == EntityType::Sheep) {
      handleSheepCollision(other);
   }

   // Простое отталкивание:
   applyCollisionPushback(other);
}


void Player::handleSheepCollision(Entity& sheep) {
   // Пытаемся атаковать овцу:
   attack(sheep);

   // Если овца умерла от нашей атаки, то восстанавливаем сытость:
   if (!sheep.isAlive()) {
      float amountHeal = (sheep.getMaxHealth() / 10.f) * 2.f;
      heal(amountHeal);
   }
}


void Player::applyCollisionPushback(const Entity& other) {
   // Направление от другого Entity к Player:
   sf::Vector2f direction = collider.getPosition() - other.getPosition();

   // Нормализуем направление:
   direction = normalizeDirection(direction);

   // Немного отталкиваем Player:
   move(direction * 0.5f); // Сила отталкивания.
}


float Player::getSatiety() const {   return satiety;   }


float Player::getMaxSatiety() const {   return maxSatiety;   }


void Player::applyInput(const PlayerInput& input) {
   direction = input.direction;

   if (input.attack)
      attackRequested = true;
}
