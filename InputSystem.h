#pragma once
#include "PlayerInput.h"
#include "InversionSystem.h"

class InputSystem {
public:
	PlayerInput getPlayerInput(const InversionState& inversion) const;
};
