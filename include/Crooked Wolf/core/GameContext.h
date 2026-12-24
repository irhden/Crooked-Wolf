#pragma once
#include <SFML/System.hpp>
#include "Crooked Wolf/systems/InversionSystem.h"
#include <vector>

// GameContext — набор данных текущего кадра, которые нужны всем сущностям игры.
// Используется как “прокладка” между игровым циклом и объектами, чтобы не было
// прямых зависимостей (например, овца не знает про игрока напрямую).
// Сюда попадают только временные данные кадра: позиция игрока, размеры мира,
// время кадра и другие параметры, которые нужны для логики update().
struct GameContext {
   sf::Vector2f playerPosition; // Позиция игрока (для Ботов).
   float playerRadius;          // Радиус игрока (для Ботов).
   std::vector<sf::Vector2f> sheepPositions;    // Позиции других овец (для Ботов).

   sf::Vector2u windowSize;     // Границы.
   float dt = 0.1f;             // Время кадра.
   float difficultyMult = 1.f;  // Коэффициент сложности.
   InversionState inversion;    // Состояние инверсии (для Игрока и для HUD).
};