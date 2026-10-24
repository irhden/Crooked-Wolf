#include "Crooked Wolf/ui/ProgressBar.h"

void ProgressBar::init(sf::Vector2f size, sf::Vector2f position, const sf::Color& colorBg, const sf::Color& colorFill) {
	setBarBg(size, position, colorBg);
	setBarFill(size, position, colorFill);
	maxSize = size;
}


void ProgressBar::draw(sf::RenderWindow& window) {
	window.draw(BarBg);
	window.draw(BarFill);
}


void ProgressBar::setValueX(float value) {
	float currentSizeX = maxSize.x * value;
	BarFill.setSize({ currentSizeX, maxSize.y });
}


void ProgressBar::setValueY(float value) {
	float currentSizeY = maxSize.y * value;
	BarFill.setSize({ maxSize.x, currentSizeY });
}


void ProgressBar::setBarBg(sf::Vector2f size, sf::Vector2f position, const sf::Color& color) {
	BarBg.setSize(size);
	BarBg.setPosition(position);
	BarBg.setFillColor(color);
}


void ProgressBar::setBarFill(sf::Vector2f size, sf::Vector2f position, const sf::Color& color) {
	BarFill.setSize(size);
	BarFill.setPosition(position);
	BarFill.setFillColor(color);
}
