#pragma once
#include <SFML/Graphics.hpp>

class Button {
public:
	Button(const sf::Font& font, const std::string& title, const unsigned int size,
		const sf::Color color, const sf::Color hoverColor, const sf::Vector2f position);

	void handleEvent(sf::Vector2f mouse);
	void update(const sf::Vector2f& mouse);
	void render(sf::RenderWindow& window);
	void reset();
	bool isPressed();

private:
	sf::Text btn;
	sf::Color clr = sf::Color::White;
	sf::Color clrHover = sf::Color::Black;
	bool pressed = false;
};