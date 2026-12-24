#pragma once
#include <SFML/Graphics.hpp>
/// <summary>
/// (Заготовка) Отвечает за работу текущей сцены. 
/// Сцена хранит в себе список объектов/НПС, графического интерфейса, скриптов и настроек для уровня.
/// </summary>
class Scene {
public:
   virtual ~Scene() = default;

   virtual void processEvents(sf::Event& event) = 0;

   virtual void update(float dt) = 0;

   virtual void render(sf::RenderWindow& window) = 0;

// Перенести и реализовать в SceneManager - который будет отвечать за смену и создание сцен. 
//   void changeScene(Scene& nextScene);
};
