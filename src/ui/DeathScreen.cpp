#include "Crooked Wolf/ui/DeathScreen.h"

DeathScreen::DeathScreen(sf::RenderWindow& window) : m_window(window) {
	overlay.setSize(sf::Vector2f(window.getSize()));   // Расстягиваем оверлей Паузы на весь экран.
	overlay.setFillColor(sf::Color(100, 0, 0, 200));     // Затемнение экрана, для четкости оверлея.
	float centerScreen = (window.getSize().x / 2) - 100;  // Центр экрана для центрирования текста и кнопок.

	// Заголовок оверлея смерти:
	title.setFont(font);
	title.setString("GAME OVER.");
	title.setCharacterSize(72);
	title.setFillColor(sf::Color::White);
	title.setPosition(centerScreen - 100, 200);
	
	// Статистика:
	survivalTimeText.setFont(font);
	survivalTimeText.setCharacterSize(28);
	survivalTimeText.setFillColor(sf::Color::White);
	survivalTimeText.setPosition(centerScreen, 320);

	sheepEatenText.setFont(font);
	sheepEatenText.setCharacterSize(28);
	sheepEatenText.setFillColor(sf::Color::White);
	sheepEatenText.setPosition(centerScreen, 355);

	dovaEatenText.setFont(font);
	dovaEatenText.setCharacterSize(28);
	dovaEatenText.setFillColor(sf::Color::White);
	dovaEatenText.setPosition(centerScreen, 390);


	// Кнопка Продолжить:
	btnRestart.setFont(font);
	btnRestart.setString("RESTART");
	btnRestart.setCharacterSize(40);
	btnRestart.setPosition(centerScreen, 460);

	// Кнопка Выйти:
	btnExit.setFont(font);
	btnExit.setString("EXIT");
	btnExit.setCharacterSize(40);
	btnExit.setPosition(centerScreen, 510);
}


void DeathScreen::handleEvent(const sf::Event& event) {
	// Если это не нажатие на ЛКМ то закрываем функцию:
	if (event.type != sf::Event::MouseButtonPressed
		&& event.mouseButton.button != sf::Mouse::Left)
		return;

	// Получаем координаты мыши в момент нажатия клавиши:
	sf::Vector2f mouse = m_window.mapPixelToCoords(
		{ event.mouseButton.x, event.mouseButton.y }
	);

	// Если нажатие было на территории кнопки Перезапуска:
	if (btnRestart.getGlobalBounds().contains(mouse)) {
		m_restart = true;
	}

	// Если нажатие было на территории кнопки Выйти:
	if (btnExit.getGlobalBounds().contains(mouse)) {
		m_exit = true;
	}
}


void DeathScreen::update() {
	sf::Vector2f mouse = m_window.mapPixelToCoords(
		sf::Mouse::getPosition(m_window)
	);

	updateButton(btnRestart, mouse);
	updateButton(btnExit, mouse);
}


void DeathScreen::render(sf::RenderWindow& window) {
	// Отображение оверлея:
	window.draw(overlay);

	// Отображение текста:
	window.draw(title);
	window.draw(survivalTimeText);
	window.draw(sheepEatenText);
	window.draw(dovaEatenText);

	// Отображение кнопок:
	window.draw(btnRestart);
	window.draw(btnExit);
}


void DeathScreen::setStats(const GameStats& stats) {
	sheepEatenText.setString(
		"Sheep eaten: " + std::to_string(stats.sheepEaten)
	);

	dovaEatenText.setString(
		"Dova eaten: " + std::to_string(stats.dovaEaten)
	);

	// Получаем общее количество секунд с таймера:
	int totalSeconds = static_cast<int>(stats.survivalTime);
	int minutes = totalSeconds / 60;		// Переводим в минуты.
	int seconds = totalSeconds % 60;		// Переводим в секунды.

	// Объединяем в читаемый вид (в строку):
	std::string time = 
		"Time survived: " + std::to_string(minutes) + ":" + (seconds < 10 ? "0" : "") + std::to_string(seconds);

	survivalTimeText.setString(time);
}


bool DeathScreen::wantsRestart() const { return m_restart; }


bool DeathScreen::wantsExit() const { return m_exit; }


void DeathScreen::reset() {
	m_restart = false;
	m_exit = false;
}


bool DeathScreen::loadFont(const std::string& path) {
	return font.loadFromFile("assets/fonts/" + path);
}


void DeathScreen::updateButton(sf::Text& button, const sf::Vector2f& mouse) {
	// Когда курсор наведён на кнопку:
	if (button.getGlobalBounds().contains(mouse)) {
		button.setFillColor(sf::Color::Red);
	}
	// Когда курсор НЕ наведён на кнопку (обычное состояние кнопки):
	else {
		button.setFillColor(sf::Color::White);
	}
}
