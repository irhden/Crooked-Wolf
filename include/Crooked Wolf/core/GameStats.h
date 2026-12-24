#pragma once

/// <summary>
/// Структура, которая содержит данные игры для статистики, которую отображает класс DeathScreen.
/// А обновляет эти данные класс игровой логики Game.
/// </summary>
struct GameStats {
   int sheepEaten = 0;        // Кол-во съеденных овец.
   int dovaEaten = 0;         // Кол-во съеденный овец типа Дова.
   float survivalTime = 0.f;  // Прожитое время в игре.
};
