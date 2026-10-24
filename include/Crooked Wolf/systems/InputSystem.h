#pragma once
#include "Crooked Wolf/entities/PlayerInput.h"
#include "Crooked Wolf/systems/InversionSystem.h"

class InputSystem {
public:
	PlayerInput getPlayerInput(const InversionState& inversion) const;
};
