#pragma once
#include <SFML/Graphics.hpp>

class ProgressBar {
public:
   ProgressBar() = default;

   void init(sf::Vector2f size, sf::Vector2f position, const sf::Color& colorBg, const sf::Color& colorFill);

   void draw(sf::RenderWindow& window);

   void setValueX(float value);

   void setValueY(float value);

private:
   sf::RectangleShape BarBg;
   sf::RectangleShape BarFill;
   sf::Vector2f maxSize;

   void setBarBg(sf::Vector2f size, sf::Vector2f position, const sf::Color& color);
   void setBarFill(sf::Vector2f size, sf::Vector2f position, const sf::Color& color);
};
