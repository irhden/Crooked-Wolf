#pragma once
#include <SFML/Graphics.hpp>

struct PlayerInput {
	sf::Vector2f direction{ 0.f, 0.f };	// ¬ектор направлени€ движени€ (координаты куда требуетс€ идти).
	bool attack = false;		// Ќажата ли клавиша атаки.
};
