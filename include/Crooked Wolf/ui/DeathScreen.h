#pragma once
#include <SFML/Graphics.hpp>
#include "Crooked Wolf/core/GameStats.h"

class DeathScreen {
public:
   DeathScreen(sf::RenderWindow& window);

   void handleEvent(const sf::Event& event);
   void update();
   void render(sf::RenderWindow& window);

   void setStats(const GameStats& stats);

   bool wantsRestart() const;
   bool wantsExit() const;

   void reset();

   bool loadFont(const std::string& path);

private:
   sf::RectangleShape overlay;

   sf::Font font;

   // Заголовок и текст статистики:
   sf::Text title;
   sf::Text sheepEatenText;
   sf::Text dovaEatenText;
   sf::Text survivalTimeText;

   // Кнопки:
   sf::Text btnRestart;
   sf::Text btnExit;

   sf::RenderWindow& m_window;

   // Логическое состояние кнопок (было ли воспроизведено нажатие по ним):
   bool m_restart = false;
   bool m_exit = false;

   void updateButton(sf::Text& button, const sf::Vector2f& mouse);
};