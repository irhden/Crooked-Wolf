#pragma once
#include "Crooked Wolf/ui/ProgressBar.h"
#include "Crooked Wolf/systems/InversionSystem.h"

class Player;  // Прединициализация, чтобы избежать подключения лишней библиотеки для этого заголовочного файла.

// HUD - отвечает за отображение интерфейса во время игрового процесса.
class HUD {
public:
   HUD(const sf::Font& font);

   void update(const Player& player, const InversionState& inversionState, float gameTime);

   void render(sf::RenderWindow& window);

private:
   ProgressBar healthBar, satietyBar;

   // Текст
   sf::Text healthText, satietyText, timeText;

   // Индикаторы (стрелки состояния) инверсии:
   sf::ConvexShape horizontalArrow;
   sf::ConvexShape verticalArrow;

   // Перевод секунд (игрового времени) в понятный формат (mm:ss).
   std::string formatTime(float timeSeconds);

   // Настройка и подготовка шкалы.
   void setupBars();

   // Настройка и подготовка текста.
   void setupText(const sf::Font& font);

   // Настройка и подготовка индикатора инверсии.
   void setupInversionIndicator();

   // Обновляет цвета стрелок в зависимости от состояния инверсии.
   void updateInversionIndicator(const InversionState& state);
};