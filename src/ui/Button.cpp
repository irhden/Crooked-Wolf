#include "Crooked Wolf/ui/Button.h"

Button::Button(const sf::Font& font, const std::string& title, const unsigned int size,
		const sf::Color color, const sf::Color colorHover, const sf::Vector2f position)
	: clr(color), clrHover(colorHover)
{
   btn.setFont(font);
   btn.setString(title);
   btn.setCharacterSize(size);
   btn.setFillColor(color);
   btn.setPosition(position);
}


void Button::handleEvent(sf::Vector2f mouse) {
	if (btn.getGlobalBounds().contains(mouse))
		pressed = true;
}


void Button::update(const sf::Vector2f& mouse) {
	// Когда курсор наведён на кнопку:
	if (btn.getGlobalBounds().contains(mouse)) {
		btn.setFillColor(clrHover);
	}
	// Когда курсор НЕ наведён на кнопку (обычное состояние кнопки):
	else {
		btn.setFillColor(clr);
	}
}


void Button::render(sf::RenderWindow& window) {
	window.draw(btn);
}


void Button::reset() {	pressed = false;	}


bool Button::isPressed() {   return pressed;  }
