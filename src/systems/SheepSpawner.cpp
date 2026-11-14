#include "Crooked Wolf/systems/SheepSpawner.h"
#include "Crooked Wolf/entities/SheepNormal.h"

#include <cstdlib>
#include <ctime>
#include <iostream>

sf::Vector2f SheepSpawner::getSpawnPosition(const sf::Vector2u& windowSize) {
   //int side = rand() % 4;  // Случайный выбор стороны для спавна.
   //float x = 0, y = 0;
   //
   //// Установка координат для спавна ЗА границами экрана:
   //switch (side) {
   //case 0:  // Слево:
   //   x = -50;
   //   y = rand() % windowSize.y;
   //   break;
   //case 1:  // Справо:
   //   x = windowSize.x + 50;
   //   y = rand() % windowSize.y;
   //   break;
   //case 2:  // Вверху:
   //   x = rand() % windowSize.x;
   //   y = -50;
   //   break;
   //case 3:  // Внизу:
   //   x = rand() % windowSize.x;
   //   y = windowSize.y + 50;
   //   break;
   //}
   //
   //return { x, y };

   // Для прототипа:
   float margin = 5.f; // чтобы не у самой границы
   float x = margin + rand() % (int)(windowSize.x - 2 * margin);
   float y = margin + rand() % (int)(windowSize.y - 2 * margin);
   return { x, y };
}


int SheepSpawner::getRandomHP(const float difficultyMult) {
	int baseHealth = 5;	// Изначальное здоровье, на которое впоследствии умножается коэффициент.
	int minMult = 2;		// Минимальный возможный множитель (чтобы у овец минимум было 10 хп).
	int maxMult = (5 * difficultyMult);	// Максимальный множитель, зависит от сложности.

	return (baseHealth * (rand() % maxMult + minMult)); // Базовое хп * на случайный множитель.
}


void SheepSpawner::adjustDifficulty(const float difficultyMult) {
   maxSheep = (7 / difficultyMult);
   spawnInterval = (3.f * difficultyMult);
}


AnimationConfig SheepSpawner::createSheepAnimationConfig(SheepType type) {
   AnimationConfig config;

   // Установка соответсвующих текстур:
   switch (type) {
   case SheepType::Normal:
      config.attackTexture = &textures.get("sheep");
      config.deathTexture = &textures.get("sheep");
      config.idleTexture = &textures.get("sheep");
      config.moveTexture = &textures.get("sheep");
      break;
   case SheepType::Bell:
      config.attackTexture = &textures.get("sheepbell");
      config.deathTexture = &textures.get("sheepbell");
      config.idleTexture = &textures.get("sheepbell");
      config.moveTexture = &textures.get("sheepbell");
      break;
   case SheepType::Cowboy:
      config.attackTexture = &textures.get("sheepcowboy");
      config.deathTexture = &textures.get("sheepcowboy");
      config.idleTexture = &textures.get("sheepcowboy");
      config.moveTexture = &textures.get("sheepcowboy");
      break;
   case SheepType::Dova:
      config.attackTexture = &textures.get("sheepdova");
      config.deathTexture = &textures.get("sheepdova");
      config.idleTexture = &textures.get("sheepdova");
      config.moveTexture = &textures.get("sheepdova");
      break;
   case SheepType::Fall:
      config.attackTexture = &textures.get("sheepfall");
      config.deathTexture = &textures.get("sheepfall");
      config.idleTexture = &textures.get("sheepfall");
      config.moveTexture = &textures.get("sheepfall");
      break;
   }

   // Набор эффектов передвижения:
   config.moveEffects = {
      AnimationConfig::AnimationEffect::Pulse
   };

   // Набор эффектов смерти:
   config.deathEffects = {
       AnimationConfig::AnimationEffect::Rotate,
       AnimationConfig::AnimationEffect::Fade
   };

   return config;
}


SheepType SheepSpawner::getRandomType(const float difficultyMult) {
   // Dova, отдельный редкий случай (0,25% = 25 / 10000):
   if ((rand() % 10000) < 25)
      return SheepType::Dova;

   // Чем выше сложность, тем чаще появляются специальные типы овец:
   int roll = rand() % 100;

   // Базовые шансы:
   float cowboyChance = 5.f;
   float bellChance = 5.f;
   float fallChance = 5.f;

   // Увеличиваем их с ростом сложности:
   cowboyChance += difficultyMult * 2.f;
   bellChance += difficultyMult * 2.f;
   fallChance += difficultyMult * 2.f;

   if (roll < cowboyChance)
      return SheepType::Cowboy;

   if (roll < cowboyChance + bellChance) 
      return SheepType::Bell;

   if (roll < cowboyChance + bellChance + fallChance)
      return SheepType::Fall;

   return SheepType::Normal;
}


// Почистить функцию:
std::vector<SheepAttribute> SheepSpawner::getRandomAttributes(SheepType type, const float difficulty) {
   std::vector<SheepAttribute> attributes;   // Текущие аттрибуты которые получит овца.

   // Аттрибут Angry:
   int angryChance = 5 + difficulty * 5;

   // Dova и Bell не могут быть Angry:
   if (type != SheepType::Dova && type != SheepType::Bell) {
      if (rand() % 100 < angryChance)
         attributes.push_back(SheepAttribute::Angry);
   }

   // Аттрибут Fast:
   int fastChance = 5 + int(difficulty) * 4;
   if (rand() % 100 < fastChance)
      attributes.push_back(SheepAttribute::Fast);

   // Аттрибуты Tank и Small:
   int sizeRoll = rand() % 100;
   int tankChance = 3 + difficulty * 2;
   int smallChance = 5 + difficulty * 2;

   // Чтобы овца не получила одновременно (Small и Tank):
   if (sizeRoll < smallChance) {
      attributes.push_back(SheepAttribute::Small);
   }
   else if (sizeRoll < smallChance + tankChance) {
      attributes.push_back(SheepAttribute::Tank);
   }

   return attributes;
}


// Почистить функцию:
void SheepSpawner::applyAttributes(EntityConfig& entityConfig, SheepConfig& sheepConfig, const std::vector<SheepAttribute>& attributes) {
   std::cout << "[sheepspawner]: This sheep has: ";
   for (SheepAttribute attribute : attributes) {
      switch (attribute) {
      case SheepAttribute::Tank:
         entityConfig.visualSize *= 1.7f;
         entityConfig.maxHealth *= 2;
         entityConfig.speed *= 1.07f;
         sheepConfig.runSpeed *= 1.07f;
         sheepConfig.panicRadius *= 1.5f;
         std::cout << " Tank";
         break;
      case SheepAttribute::Small:
         entityConfig.visualSize *= 0.7f;
         entityConfig.maxHealth *= 0.7f;
         sheepConfig.panicRadius *= 0.7f;
         std::cout << " Small";
         break;
      case SheepAttribute::Fast:
         entityConfig.speed *= 2;
         sheepConfig.runSpeed *= 2;
         sheepConfig.panicRadius *= 1.07f;
         std::cout << " Fast";
         break;
      case SheepAttribute::Angry:
         entityConfig.damage *= 1.5f;
         sheepConfig.panicRadius *= 1.5f;
         std::cout << " Angry";
         break;
      }
   }
   std::cout << ".\n\n";
}


SheepSpawner::SheepSpawner(TextureManager& textures)
   : textures(textures), spawnTimer(0.f), spawnInterval(3.f), maxSheep(7)
{}


// Почистить функцию:
void SheepSpawner::update(EntityManager& entities, GameContext& context) {
   spawnTimer += context.dt;
   adjustDifficulty(context.difficultyMult);

   // Проверяем, не настало ли время для спавна:
   if (spawnTimer < spawnInterval)
      return;

   // Обнуляем таймер спавна и считаем сколько сейчас есть овец на карте:
   spawnTimer = 0.f;    // Обнуляем таймер спавна.
   int currentSheepCount = entities.countByType(EntityType::Sheep);

   // Проверяем кол-во овец на лимит для спавна:
   if (currentSheepCount > maxSheep)
      return;


   // Основные параметры для овец:
   sf::Vector2f pos = getSpawnPosition(context.windowSize);    // Получаем случайное местоположение для спавна.
   SheepType type = getRandomType(context.difficultyMult);   // Выбирается случайный тип овцы в зависимости от сложности и шанса появления.
   AnimationConfig cfganim = createSheepAnimationConfig(type);

   // Основные характеристики (по умолчанию):
   EntityConfig cfg;
   cfg.visualSize = 150.f;
   cfg.damage = 10.f + (1 * context.difficultyMult);
   cfg.maxHealth = getRandomHP(context.difficultyMult);      // Получаем случайное значение здоровья.

   // Основные характеристики для овцы:
   SheepConfig cfgsheep;
   cfgsheep.panicRadius = 3.5f;
   cfgsheep.runSpeed = 285.f + (1 * context.difficultyMult);
   cfgsheep.type = type;

   // Параметры (аттрибуты) для овцы определённого типа:
   std::vector<SheepAttribute> attributes = getRandomAttributes(type, context.difficultyMult);
   applyAttributes(cfg, cfgsheep, attributes);
   cfgsheep.attributes = attributes;


   // Добавление новоиспеченной овцы в стадо:
   ///// Здесь создаётся только ОБЫЧНАЯ овца, а нужно будет сделать так чтобы создавалась овца нужного типа.
   ///// + Тогда в конструкторе дова прописать чтобы она получала имя Дова.
   entities.add(std::make_unique<SheepNormal>(pos, cfg, cfganim, cfgsheep));
}


void SheepSpawner::reset() {
   spawnTimer = 0.f;
   spawnInterval = 3.f;
   maxSheep = 7;
}

