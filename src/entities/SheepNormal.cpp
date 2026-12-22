#include "Crooked Wolf/entities/SheepNormal.h"

void SheepNormal::updateActive(const GameContext& context) {
	runMove(context.dt);
}
