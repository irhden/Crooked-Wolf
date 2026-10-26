#include <memory>
#include <iostream>  // Для отладки и вывода в консоль.

#include "Crooked Wolf/core/Game.h"
#include "Crooked Wolf/core/GameStats.h"

#include "Crooked Wolf/entities/Player.h"
#include "Crooked Wolf/entities/Sheep.h"


Game::Game() : 
   window(sf::VideoMode(windowSizeX, windowSizeY), "Crooked Wolf", sf::Style::Close),
   pauseMenu(window), sheepSpawner(textures), deathScreen(window) 
{
   srand(int(time(nullptr)));   
   loadAssets();
   initEntities();
}


void Game::run() {
   srand(int(time(nullptr)));

   // Основной игровой цикл:
   while (window.isOpen()) {
      processEvents();
      update();
      render();
   }
}


void Game::processEvents() {
   sf::Event event;

   while (window.pollEvent(event)) {
      // Закрытие окна:
      if (event.type == sf::Event::Closed)
         window.close();

      // Обработка нажатых клавиш:
      if (event.type == sf::Event::KeyPressed) {
         // Если нажали на клавишу ESCAPE:
         if (event.key.code == sf::Keyboard::Escape) { 
            togglePause(); 
         }
      }

      // Обработка события под текущее состояние игры:
      handleStateEvent(event);
   }
}


void Game::handleStateEvent(const sf::Event& event) {
   // В зависимости от состояния игры, запускаем нужный Обработчик событий:
   switch (state) {
   case GameState::Playing:
      // Nothing yet.
      break;
   case GameState::Paused:
      pauseMenu.handleEvent(event);
      break;
   case GameState::GameOver:
      deathScreen.handleEvent(event);
      break;
   }
}


void Game::update() {
   switch (state) {
   case GameState::Playing:
      updatePlaying();
      break;
   case GameState::Paused:
      updatePaused();
      break;
   case GameState::GameOver:
      updateGameOver();
      break;
   }
}


void Game::render() {
   window.clear();      // Очистка кадра.

   // Рендер (Отрисовка):
   window.draw(background);         // Отрисовка фона.
   entityManager.render(window);    // Отрисовка всех существ.

   switch (state) {
   case GameState::Playing:
      hud.render(window);
      break;
   case GameState::Paused:
      pauseMenu.render(window);
      break;
   case GameState::GameOver:
      deathScreen.render(window);
      break;
   }

   window.display();
}


void Game::restartGame() {
   // Обнуляем статистику
//   stats = GameStats{};

   // Сбрасываем игровое время
   gameTime = 0.f;

   // Сбрасываем difficulty
   context.difficultyMult = 1.f;

   // Перезапускаем clock
   clock.restart();

   inversionSystem.reset();

   sheepSpawner.reset();

   // Удаляем старые сущности
   entityManager.clear();

   // Создаём нового игрока и начальные сущности
   initEntities();

   // Сбрасываем меню смерти
   deathScreen.reset();

   // Возвращаемся в игру
   state = GameState::Playing;
}


///////  ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ:    ///////  


void Game::loadAssets() {
   // Загрузка текстур Фона:
   textures.load("background", "background.png");    // Фон.
   
   // Загрузка текстур Игрока:
   textures.load("grey_wolf_idle", "wolves/grey_wolf/grey_wolf_idle.png");    // В покое.
   textures.load("grey_wolf_walk", "wolves/grey_wolf/grey_wolf_walk.png");    // В движении.
   textures.load("grey_wolf_attack", "wolves/grey_wolf/grey_wolf_attack.png");  // Атакует.
   textures.load("grey_wolf_dead", "wolves/grey_wolf/grey_wolf_dead.png");    // Умирает.

   // Загрузка текстур Овец:
   textures.load("sheep", "sheep/sheep.png");               // Обычная.
   textures.load("sheepbell", "sheep/sheepbell.png");       // С колокольчиком.
   textures.load("sheepcowboy", "sheep/sheepcowboy.png");   // Ковбой.
   textures.load("sheepdova", "sheep/sheepdova.png");       // Редкая Дова.
   textures.load("sheepfall", "sheep/sheepfall.png");       // Осенняя.


   // Установка текстур:
   background.setTexture(textures.get("background"));    // Фон.

   // Масштабирование фона под размер окна:
   sf::Vector2u textureSize = textures.get("background").getSize();
   background.setScale(
      (float)windowSizeX / textureSize.x,
      (float)windowSizeY / textureSize.y
   );

   // Загрузка шрифтов:
   hud.loadFont("OpenSans-Medium.ttf");
   pauseMenu.loadFont("OpenSans-Medium.ttf");
   deathScreen.loadFont("OpenSans-Medium.ttf");
}


void Game::initEntities() {
   EntityConfig playerConfig = createPlayerConfig();
   AnimationConfig playerAnimationCfg = createPlayerAnimationConfig();

   // Добавление Игрока в менеджер существ:
   entityManager.add(
      std::make_unique<Player>(
         sf::Vector2f(windowSizeX / 2, windowSizeY / 2),  // позицию Игрока выставляем по середине экрана;
         playerConfig,
         playerAnimationCfg
      )
   );
}


EntityConfig Game::createPlayerConfig() {
   // Характеристики для Игрока:
   EntityConfig playerConfig;

   playerConfig.maxHealth = 100.f;
   playerConfig.speed = 300.f;
   playerConfig.damage = 5.f;
   playerConfig.visualSize = 200.f;

   return playerConfig;
}


AnimationConfig Game::createPlayerAnimationConfig() {
   AnimationConfig config;

   // Текстуры:
   config.idleTexture = &textures.get("grey_wolf_idle");
   config.moveTexture = &textures.get("grey_wolf_walk");
   config.attackTexture = &textures.get("grey_wolf_attack");
   config.deathTexture = &textures.get("grey_wolf_dead");

   // Включение эффектов при движении:
   config.moveEffects = {
    AnimationConfig::AnimationEffect::Pulse
   };

   return config;
}


// УБРАТТ
//AnimationConfig Game::createSheepAnimationConfig() {
//   AnimationConfig config;
//
//   //// Текстуры:
//   //config.idleTexture = &textures.get("sheep");
//   //config.moveTexture = &textures.get("sheep");
//   //config.attackTexture = &textures.get("sheep");
//   //config.deathTexture = &textures.get("sheep");
//
//   //// Включение эффектов при движении:
//   //config.moveEffects = {
//   //    AnimationConfig::AnimationEffect::Pulse
//   //};
//
//   //// Включение эффектов при смерти:
//   //config.deathEffects = {
//   //    AnimationConfig::AnimationEffect::Rotate,
//   //    AnimationConfig::AnimationEffect::Fade
//   //};
//
//   return config;
//}


// УБРАТЬ ИЛИ ПЕРЕДЕЛАТЬ:
sf::Vector2f Game::getScaleFactor() const {
   sf::Vector2f base(1600.f, 900.f);
   sf::Vector2f current(window.getSize());

   return {
       current.x / base.x,
       current.y / base.y
   };
}


// УБРАТЬ ИЛИ ПЕРЕДЕЛАТЬ:
void Game::applyVisualScale() {
   sf::Vector2f scale = getScaleFactor();
   std::vector<std::unique_ptr<Entity>>& allEntities = entityManager.getAll();

   for (auto& e : allEntities) {
   //   e->setVisualScale(scale.x);
   }
}


void Game::updateGameContext() {
   // Заполняем GameContext, для работы с данными внутри других классов:
   context.dt = clock.restart().asSeconds();
   context.difficultyMult += context.dt * (0.01f);
   gameTime += context.dt;
   context.windowSize = window.getSize();       // На случай, если размер окна будет изменён.

   // Обновляем данные для системы инверсии:
//   inversionSystem.update(context.dt);
//   context.inversion = inversionSystem.getState();

   // Для координации Ботов:
   Entity* player = entityManager.getByType(EntityType::Player);
   context.playerPosition = player->getPosition();
   context.playerRadius = player->getColliderRadius();
}


void Game::updateEntities() {
   Player* player = dynamic_cast<Player*>(entityManager.getByType(EntityType::Player));

   if (player) {
      PlayerInput input = inputSystem.getPlayerInput(context.inversion);
      player->applyInput(input);
   }

   // Логика сущностей:
   sheepSpawner.update(entityManager, context);
   entityManager.update(context);

   // Проверяем жив ли игрок, если нет - меняем состояние игры на GameOver:
   checkGameOver();
}


void Game::updateUI() {
   // Обновление интерфейса:
   Entity* playerEntity = entityManager.getByType(EntityType::Player);

   if (playerEntity) {
      Player* player = static_cast<Player*>(playerEntity);
      hud.update(*player, inversionSystem.getState(), gameTime);
   }
}


void Game::updatePlaying() {
   updateGameContext();
   updateEntities();
   updateUI();
}


void Game::updatePaused() {
   // Обработка событий во время экрана паузы:
   pauseMenu.update();

   // Если была нажата кнопка Продолжить в меню Паузы, тогда меняем состояние игры и сбрасываем время:
   if (pauseMenu.wantsContinue()) {
      state = GameState::Playing;
      clock.restart();  // Чтобы после паузы, не было резкого перехода.
      pauseMenu.reset();
   }

   // Если была нажата кнопка Выйти в меню Паузы, тогда закрываем окно:
   if (pauseMenu.wantsExit()) {
      window.close();
   }
}


void Game::updateGameOver() {
   deathScreen.update();

   // Если была нажата кнопка Рестарт в меню Проигрыша, тогда презапускаем игру:
   if (deathScreen.wantsRestart()) {
      restartGame();
   }

   // Если была нажата кнопка Выйти в меню Проигрыша, тогда закрываем окно:
   if (deathScreen.wantsExit()) {
      window.close();
   }
}


void Game::checkGameOver() {
   Entity* player = entityManager.getByType(EntityType::Player);
  
   // Проверяем состояние Игрока, и если он мёртв, то собираем статистику за игру + меняем состояние игры:
   if (!(player && player->isAlive())) {
      state = GameState::GameOver;
      deathScreen.setStats(getGameStats());
   }
}


void Game::togglePause() {
   // Если играли, то ставим на паузу:
   if (state == GameState::Playing) {
      state = GameState::Paused;
   }

   //Если уже было на паузе, тогда отменяем её:
   else if (state == GameState::Paused) {
      state = GameState::Playing;
      clock.restart();        // Сбрасываем время после паузы, чтобы delta не было большим.
   }
}


GameStats Game::getGameStats() {
   GameStats stats;
   stats.sheepEaten = entityManager.getCountSheepEaten();
   stats.dovaEaten = entityManager.getCountDovaEaten();
   stats.survivalTime = gameTime;
   return stats;
   // @Lord_NeoColossant
}
