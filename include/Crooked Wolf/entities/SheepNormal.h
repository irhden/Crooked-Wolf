#pragma once
#include "Crooked Wolf/entities/Sheep.h"

class SheepNormal : public Sheep {
public:
	// Разрешить классу использовать	конструкторы базового класса Sheep:
	using Sheep::Sheep;

protected:
	void updateActive(const GameContext& context) override;
};
