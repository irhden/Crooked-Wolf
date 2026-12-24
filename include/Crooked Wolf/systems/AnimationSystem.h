#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

// Список состояний у анимации
enum class AnimationState {
   Idle,
   Move,
   Attack,
   Death
};


// Список настроек для анимации объекта
struct AnimationConfig {
   const sf::Texture* idleTexture = nullptr;
   const sf::Texture* moveTexture = nullptr;
   const sf::Texture* attackTexture = nullptr;
   const sf::Texture* deathTexture = nullptr;

   // Список эффектов анимаций
   enum class AnimationEffect {
      None,
      Pulse,
      Rotate,
      Fade,
      Flash
   };

   std::vector<AnimationEffect> deathEffects;   // Список эффектов для анимации смерти.
   std::vector<AnimationEffect> moveEffects;    // Список эффектов для анимации движения.

   // Список продолжительности всех анимаций которым это нужно:
   float attackDuration = 3.f;
   float deathDuration = 0.5f;
   float flashDuration = 0.12f;
};


// Система анимаций, которая следит за текущим состоянием объекта и проигрывает нужную анимацию:
class AnimationSystem {
public:
   /// <summary>
   /// Конструктор системы Анимации.
   /// </summary>
   /// <param name="sprite">Ссылка на спрайт объекта, для возможности изменения под нужные анимации.</param>
   /// <param name="config">Список настроек для анимаций объекта.</param>
   AnimationSystem(sf::Sprite& sprite, const AnimationConfig& config);

   void update(float dt);

   bool setState(AnimationState newState);
   void setDirection(float x);

   float getDirection() const;
   float getAnimationScale() const;

   bool isFinished() const;
   void applyFlash();


private:
   sf::Sprite& sprite;        // Ссылка на спрайт объекта для возможности изменения.
   AnimationConfig config;    // Текущий список настроек для анимаций.

   AnimationState state = AnimationState::Idle;      // Текущее состояние анимации.
   float timer = 0.f;         // Таймер анимации.
   float duration = 0.f;      // Продолжительность текущего состояния анимации.
   bool finished = false;     // Завершена ли анимация?
   float directionX = 1.f, directionY = 1.f;    // Направление для корректного отображение анимации.

   // Дополнительный масштаб от анимации. (Например pulse = 1.05 означает увеличение на 5%):
   float animationScale = 1.f;

private:
   void updateIdle();
   void updateMove();
   void updateAttack();
   void updateDeath();
   void updateFlash();

   void setTexture(const sf::Texture* texture);
   void applyPulse(float progress);
   void applyFade(float progress);
   void applyRotation(float progress);
};