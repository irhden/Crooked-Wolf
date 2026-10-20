#include "Game.h"

int main() {
   Game game;
   game.run();
   return 0;
}


/* FEATURES IN GAME:
* Sheep (avoiding obstacles and other sheep)
* Fix Sheep spawner (Spawn out of bounds and after move in the map)
* UI (health, satiety, inverse indicate, time)
* 
* 
// [!]DONE LIST:
* Borders of Map [DONE]
* Satiety system (hungry & health) [DONE]
* Wolf attack [DONE]
* Diyng system [DONE]
* Textures (ResourceManager) [DONE]
* Spawner of Sheeps (7 max) [DONE]
* 
* 
// AFTER:
* Move sfml files into sfml folder & move source files into src folder (HARD)
* Make & add a Logging System (HARD)
* Increasing speed (acceleration)
* Level Difficulty (с повышением сложности: снижение частоты спавна овец, голод усиливается, скорость волка растёт)
*/
