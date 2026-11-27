#include "Crooked Wolf/ui/GameOverOverlay.h"

GameOverOverlay::GameOverOverlay(sf::RenderWindow& window, const sf::Font& font) :
	Overlay(window, font, "GAME OVER", sf::Color(100, 0, 0, 200))
{
	// Создание текста статистики (пока без текста):
	int fontSize = 28;
	lblSurvivalTime = addLabel("", fontSize, sf::Color::White, { centerScreen, 320 });
	lblSheepEaten = addLabel("", fontSize, sf::Color::White, { centerScreen, 355 });
	lblDovaEaten = addLabel("", fontSize, sf::Color::White, { centerScreen, 390 });

	// Создание кнопок:
	btnRestart = addButton("RESTART", 40, sf::Color::White, sf::Color::Red, { centerScreen, 460 });
	btnExit = addButton("EXIT", 40, sf::Color::White, sf::Color::Red, { centerScreen, 510 });
}


void GameOverOverlay::setStats(const GameStats& stats) {
	// Получаем общее количество секунд с таймера:
	int totalSeconds = static_cast<int>(stats.survivalTime);
	int minutes = totalSeconds / 60;		// Переводим в минуты.
	int seconds = totalSeconds % 60;		// Переводим в секунды.

	// Объединяем в читаемый вид (в строку):
	std::string time = 
		"Time survived: " + std::to_string(minutes) + ":" + (seconds < 10 ? "0" : "") + std::to_string(seconds);

	labels[lblSurvivalTime].setString(time);

	labels[lblSheepEaten].setString(
		"Sheep eaten: " + std::to_string(stats.sheepEaten)
	);

	labels[lblDovaEaten].setString(
		"Dova eaten: " + std::to_string(stats.dovaEaten)
	);
}


bool GameOverOverlay::wantsRestart() { return buttons[btnRestart].isPressed(); }


bool GameOverOverlay::wantsExit() { return buttons[btnExit].isPressed(); }
