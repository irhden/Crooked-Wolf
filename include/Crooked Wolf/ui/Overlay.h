#pragma once
#include <vector>
#include "Crooked Wolf/ui/Button.h"

class Overlay {
public:
   Overlay(sf::RenderWindow& window, const sf::Font& font, const std::string& title, sf::Color background);

   void handleEvent(const sf::Event& event);
   void update();
   void render(sf::RenderWindow& window);
   void reset();

protected:
   sf::RenderWindow& m_window;
   sf::RectangleShape m_background;
   const sf::Font& m_font;
   
   sf::Text m_title;
   std::vector<sf::Text> labels; // Потом реализую класс Label.
   std::vector<Button> buttons;
   float centerScreen = 0.f;

   // Возвращает индекс текста, чтобы можно было обращаться к элементу:
   int addLabel(const std::string& text, unsigned int size, sf::Color color, sf::Vector2f pos);

   // Возвращает индекс кнопки, чтобы можно было обращаться к элементу:
   int addButton(const std::string& text, unsigned int size, sf::Color color, sf::Color hover, sf::Vector2f pos);
};
