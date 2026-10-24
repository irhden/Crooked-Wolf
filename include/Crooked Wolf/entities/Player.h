#pragma once
#include "Crooked Wolf/entities/Entity.h"
#include "Crooked Wolf/systems/InversionSystem.h"
#include "Crooked Wolf/entities/PlayerInput.h"


class Player : public Entity {
private:
   float satiety, maxSatiety;                      // Параметры сытости.
   float attackTimer = 0.f, attackDelay = 1.f;     // Задержка для атаки во избежании спама атак.

   // Обновление сытости:
   void satietyUpdate(const float dt);

   // Восстановление сытости на amount:
   void heal(const float amount);

   // Возвращает текущий тип класса из списка EntityType в Entity:
   EntityType getEntityType() const override;

   void attack(Entity& target);

   // Обработка действий с овцой при столкновении с ней:
   void handleSheepCollision(Entity& sheep);

   // Применение отталкивания:
   void applyCollisionPushback(const Entity& other);


public:
   Player(const sf::Vector2f position, const EntityConfig& cfg, const AnimationConfig& animation);

   // Обновление параметров игрока:
   void update(const GameContext& context) override;

   // Обработка столкновений:
   void onCollision(Entity& other) override;

   // Предоставляет текущее значение сытости:
   float getSatiety() const;

   // Предоставляет максимальное значение сытости:
   float getMaxSatiety() const;

   // Применяет данные переданные с ввода:
   void applyInput(const PlayerInput& input);
};
