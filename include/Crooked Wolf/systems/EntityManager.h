#pragma once
#include <vector>
#include <memory>
#include "Crooked Wolf/entities/Entity.h"

/*
* Управляет всеми сущностями которые имеются в данный момент на игровой карте, при этом,
* абсолютно ничего не зная о них, никак их не настраивает, а лишь позволяет им быть,
* и взаимодействовать друг с другом в мире.
*/
class EntityManager {
private:
   std::vector<std::unique_ptr<Entity>> entities;
   int sheepEaten = 0, dovaEaten = 0;  // Счётчики убитых овец.

public:
   // Добавляет новую сущность в список:
   void add(std::unique_ptr<Entity> entity);

   // Логика всех сущностей:
   void update(GameContext& context);

   // Отрисовка всех сущностей:
   void render(sf::RenderWindow& window);

   // Очищает систему сущностей от мёртвых:
   void removeDead();

   // Обработка коллизий сущностей:
   void handleCollision();

   // Возвращает ссылку на существо с соответсвующим типом:
   Entity* getByType(const EntityType type) const;

   // Возвращает кол-во существ указанного типа:
   int countByType(const EntityType type) const;

   // Возвращает весь список существ:
   std::vector<std::unique_ptr<Entity>>& getAll();

   // Возвращает количество съеденных овец:
   int getCountSheepEaten() const;

   // Возвращает количество съеденных овец типа Дова:
   int getCountDovaEaten() const;

   // Сброс статистики о съеденных овец:
   void clear();

   // Отладочная отрисовка:
   void renderDebug(sf::RenderWindow& window);
};
