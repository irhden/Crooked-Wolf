#include "Crooked Wolf/entities/SheepNormal.h"

void SheepNormal::updateActive(const GameContext& context) {
   sf::Vector2f toPlayer =
      context.playerPosition - getPosition();

   sf::Vector2f fleeDirection =
      normalizeDirection(-toPlayer);

   sf::Vector2f wallDirection =
      avoidWalls(context.windowSize);

   direction = normalizeDirection(
      fleeDirection + wallDirection * 2.f
   );
//	sf::Vector2f wallDirection = avoidWalls(context.windowSize);
//	direction = normalizeDirection(direction + wallDirection * 2.f);
	runMove(context.dt);
}
