#include "Crooked Wolf/systems/InputSystem.h"

PlayerInput InputSystem::getPlayerInput(const InversionState& inversion) const {
   PlayerInput input;
   float x = 0.f, y = 0.f;

   // Проверка нажатых клавиш и формирование вектора движения:
   if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) y -= 1.f;   // Вверх.
   if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) y += 1.f;   // Вниз.
   if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) x -= 1.f;  // Влево.
   if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) x += 1.f;  // Вправо.

   // Если ось X инвертирована, то меняем направление:
   if (inversion.invertX) {
      x *= -1;
   }
   // Если ось Y инвертирована, то меняем направление:
   if (inversion.invertY) {
      y *= -1;
   }

   // Нормализация вектора, чтобы скорость по диагонали не была больше:
   float length = std::sqrt(x * x + y * y);

   if (length > 0.f) {
      x /= length;
      y /= length;
   }

   // Передача данных в систему ввода:
   input.direction = { x, y };
   input.attack = sf::Keyboard::isKeyPressed(sf::Keyboard::Space);
   return input;
}
