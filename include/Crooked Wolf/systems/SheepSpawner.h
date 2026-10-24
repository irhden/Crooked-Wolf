#pragma once
#include <SFML/System.hpp>
#include "Crooked Wolf/core/GameContext.h"
#include "Crooked Wolf/systems/EntityManager.h"
#include "Crooked Wolf/systems/TextureManager.h"
#include "Crooked Wolf/entities/Sheep.h"

class SheepSpawner {
private:
   float spawnTimer = 0.f, spawnInterval = 3.f;
   int maxSheep = 8;
   TextureManager& textures;

private:
   sf::Vector2f getSpawnPosition(const sf::Vector2u& windowSize);

   int getRandomHP(const float difficultyMult);

   void adjustDifficulty(const float difficultyMult);

   AnimationConfig createSheepAnimationConfig(SheepType type);

   SheepType getRandomType(const float difficultyMult);

   std::vector<SheepAttribute> getRandomAttributes(SheepType type, const float difficulty);

   void applyAttributes(EntityConfig& entityConfig, SheepConfig& sheepConfig, const std::vector<SheepAttribute>& attributes);

public:
   SheepSpawner() = default;

   SheepSpawner(TextureManager& textures);

   void update(EntityManager& entities, GameContext& context);

   void reset();
};