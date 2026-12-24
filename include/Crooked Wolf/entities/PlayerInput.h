#pragma once
#include <SFML/Graphics.hpp>

struct PlayerInput {
	sf::Vector2f direction{ 0.f, 0.f };	// Вектор направления движения (координаты куда требуется идти).
	bool attack = false;		// Нажата ли клавиша атаки.
};
