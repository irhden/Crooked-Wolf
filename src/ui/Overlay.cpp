#include "Crooked Wolf/ui/Overlay.h"

Overlay::Overlay(sf::RenderWindow& window, const sf::Font& font,
		const std::string& title, sf::Color background)
	: m_window(window), m_font(font)
{	
	m_background.setSize(sf::Vector2f(window.getSize()));
	m_background.setFillColor(background);

	m_title.setFont(m_font);
	m_title.setString(title);
	m_title.setCharacterSize(72);
	m_title.setFillColor(sf::Color::White);

	// Центр экрана для центрирования текста и кнопок:
	centerScreen = (window.getSize().x / 2) - 100;
	m_title.setPosition(centerScreen, 200);
}


void Overlay::handleEvent(const sf::Event& event) {
	// Если это не нажатие на ЛКМ то закрываем функцию:
	if (event.type != sf::Event::MouseButtonPressed
		|| event.mouseButton.button != sf::Mouse::Left)
		return;

	// Получаем координаты мыши в момент нажатия клавиши:
	sf::Vector2f mouse = m_window.mapPixelToCoords(
		{ event.mouseButton.x, event.mouseButton.y }
	);

	// Если нажатие было на территории кнопок:
	for (auto& b : buttons) {
		b.handleEvent(mouse);
	}
}


void Overlay::update() {
	sf::Vector2f mouse = m_window.mapPixelToCoords(
		sf::Mouse::getPosition(m_window)
	);

	for (auto& b : buttons) {
		b.update(mouse);
	}
}


void Overlay::render(sf::RenderWindow& window) {
	window.draw(m_background);
	window.draw(m_title);
	
	for (auto& l : labels) {
		window.draw(l);
	}

	for (auto& b : buttons) {
		b.render(window);
	}
}

void Overlay::reset() {
	for (auto& b : buttons) {
		b.reset();
	}
}

int Overlay::addLabel(const std::string& text, unsigned int size, sf::Color color, sf::Vector2f pos) {
	// Временный объект для перемещения внутрь вектора Label.
	// Когда реализую класс Label, изменю создание и добавление через emplace_back().
	sf::Text temp;
	temp.setFont(m_font);
	temp.setString(text);
	temp.setCharacterSize(size);
	temp.setFillColor(color);
	temp.setPosition(pos);
	labels.push_back(temp);
	return (labels.size() - 1);
}

int Overlay::addButton(const std::string& text, unsigned int size, sf::Color color, sf::Color hover, sf::Vector2f pos) {
	buttons.emplace_back(m_font, text, size, color, hover, pos);
	return (buttons.size() - 1);
}
