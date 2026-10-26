#pragma once
// Core:
#include "Crooked Wolf/core/GameStats.h"

// Systems:
#include "Crooked Wolf/systems/EntityManager.h"
#include "Crooked Wolf/systems/TextureManager.h"
#include "Crooked Wolf/systems/SheepSpawner.h"
#include "Crooked Wolf/systems/InputSystem.h"
#include "Crooked Wolf/systems/AnimationSystem.h"

// UI:
#include "Crooked Wolf/ui/HUD.h"
#include "Crooked Wolf/ui/PauseOverlay.h"
#include "Crooked Wolf/ui/DeathScreen.h"

//struct AppSettings {
//   float masterVolume = 1.0f;
//   float musicVolume = 0.8f;
//   float sfxVolume = 1.0f;
//
//   sf::Vector2u resolution = { 1600, 900 };
//   bool fullscreen = false;
//};


enum class GameState {
   Playing,
   Paused,
   GameOver
};


class Game {
public:
   Game();
   void run();


private:
   float gameTime = 0.f;
   int windowSizeX = 1600, windowSizeY = 800;   // Захардкоженные размеры окна, тк у меня не получается в адаптивность.
   sf::RenderWindow window;
   sf::Clock clock;

   // Данные кадра (прослойка между классами, дабы избежать ненужных указателей и зависимостей):
   GameContext context;
   // Systems:
   GameState state = GameState::Playing;
   InversionSystem inversionSystem;
   InputSystem inputSystem;

   // Managers:
   TextureManager textures;         // Хранит в себе все нужные текстуры для работы.
   EntityManager entityManager;     // Автоматически управляет всеми сущностями на карте.
   SheepSpawner sheepSpawner;       // Отвечает за спавн овец, их регулярность и тип.

   // UI:
   sf::Sprite background;
   HUD hud;
   PauseOverlay pauseMenu;
   DeathScreen deathScreen;


private:
///// ОСНОВНЫЕ ПРОЦЕССЫ ИГРЫ ////////

   // Обработчик событий.
   void processEvents();

   // Обработчик события для текущего состояния игры.
   void handleStateEvent(const sf::Event& event);

   void update();
 
   // Основной рендер всех сцен и объектов.
   void render();

   // Перезапуск игры:
   void restartGame();


////// Вспомогательные функции для игры //////

   // Загрузка текстур, шрифтов и звуков.
   void loadAssets();

   // Инициализация существ на карте (включая Игрока).
   void initEntities();
   EntityConfig createPlayerConfig();
   AnimationConfig createPlayerAnimationConfig();
   AnimationConfig createSheepAnimationConfig();

   // Масштабирование и адаптивность под разрешение экрана.
   sf::Vector2f getScaleFactor() const;
   void applyVisualScale();

   void updateGameContext();
   void updateEntities();   
   void updateUI();

   // Обновление состояний игры:
   void updatePlaying();
   void updatePaused();
   void updateGameOver();

   void checkGameOver();
   void togglePause();
   GameStats getGameStats();
};
/*
[] Атака у овец
[] Атака у Игрока (по нажатию)
[] Исправить ИИ у овец
[] Вынести анимацию получения урона из Entity в Animation
[] Система Анимации
   [] Обработка направления
   [] Обработка состояния объекта
   [] Проигрывание анимаций
   [] Вынести animation.setState() из entity.update()
[] Полировка
[X] Сборка через CMake

* Потом:
[] Система Анимаций (Загрузка атласа, нарезка фреймов, проигрыватель, обработка направления)
[] Panic (простая версия: Если у другой овцы которая входит в радиус паники состояние = Паника, значит тоже бежим)
[] Sound system
*/

