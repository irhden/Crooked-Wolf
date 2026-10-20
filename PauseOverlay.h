#pragma once
#include <SFML/Graphics.hpp>

class PauseOverlay
{
public:
   PauseOverlay(sf::RenderWindow& window);

   void handleEvent(const sf::Event& event);
   void update();
   void render(sf::RenderWindow& window);

   bool loadFont(const std::string& path);

   bool wantsContinue() const;
   bool wantsExit() const;
   void reset();

private:
   // UI
   sf::RectangleShape overlay;
   sf::Font font;
   sf::Text title;
   sf::Text btnContinue;
   sf::Text btnExit;
   sf::RenderWindow& m_window;

   bool m_continue = false;
   bool m_exit = false;

   void updateButton(sf::Text& button, const sf::Vector2f& mouse);
};
