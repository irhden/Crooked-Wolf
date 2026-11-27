#pragma once
#include "Crooked Wolf/ui/Overlay.h"
#include "Crooked Wolf/core/GameStats.h"

class GameOverOverlay : public Overlay {
public:
   GameOverOverlay(sf::RenderWindow& window, const sf::Font& font);

   void setStats(const GameStats& stats);
   bool wantsRestart();
   bool wantsExit();

private:
   // Индексы ("указатели") для текста статистики в списке Лейблов:
   int lblSheepEaten, lblDovaEaten, lblSurvivalTime;
   
   // Индексы ("указатели") для кнопок в списке Кнопок:
   int btnRestart, btnExit;
};