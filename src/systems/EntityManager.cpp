#include "Crooked Wolf/systems/EntityManager.h"
#include "Crooked Wolf/entities/Sheep.h"
#include <algorithm>

void EntityManager::add(std::unique_ptr<Entity> entity) {
   entities.push_back(std::move(entity));
}


void EntityManager::update(GameContext& context) {
   for (auto& e : entities) {
      e->update(context);
      e->clampToBounds(context.windowSize);
   }

   handleCollision();
   removeDead();
}


void EntityManager::render(sf::RenderWindow& window) {
   for (auto& e : entities) {
      e->render(window);
   }
}


void EntityManager::removeDead() {
   // С помощью remove_if, получаем иттератор на начало мусорных объектов (мертвых):
   auto newEnd = std::remove_if(entities.begin(), entities.end(),
      [&](const std::unique_ptr<Entity>& e)
      {
         // Проверяем умерла ли данная сущность:
         if (!e->isAlive()) {
            // Если это была овца, тогда увеличиваем счётчик убитых овец (пока что такая реализация):
            if (e->getEntityType() == EntityType::Sheep) {
               sheepEaten++;

               // Далее проверяем какая овца была убита, нам нужно проверить что это была овца Дова:
               Sheep* sheep = dynamic_cast<Sheep*>(e.get());
               if (sheep && sheep->getSheepType() == SheepType::Dova) {
                  dovaEaten++;   // Так как это Дова, то увеличиваем счётчик съеденных Дова.
               }
            }

            return true;   // Тк объект мертвый, посылаем сигнал чтоб его в конец очереди и убрали. 
         }

         return false; // Если же живой объект, тогда оставляем и не трогаем.
      });

   // Всё от newEnd до entities.end() теперь считается "мусором", который нужно удалить:
   entities.erase(newEnd, entities.end());
}


void EntityManager::handleCollision() {
   // Обработка коллизий:
   for (int i = 0; i < entities.size(); i++) {
      for (int j = i + 1; j < entities.size(); j++) {
         if (entities[i]->isColliding(*entities[j])) {
            entities[i]->onCollision(*entities[j]);
            entities[j]->onCollision(*entities[i]);
         }
      }
   }
}


void EntityManager::clear() {
   entities.clear();
   sheepEaten = 0;
   dovaEaten = 0;
}


void EntityManager::renderDebug(sf::RenderWindow& window) {
   for (auto& e : entities) {
      e->_drawDebug(window);
   }
}


std::vector<std::unique_ptr<Entity>>& EntityManager::getAll() {
   return entities;
}


int EntityManager::countByType(const EntityType type) const {
   int count = 0;

   for (auto& e : entities) {
      if (e->getEntityType() == type && e->isAlive())
         count++;
   }

   return count;
}


Entity* EntityManager::getByType(const EntityType type) const {
   for (auto& e : entities) {
      if (e->getEntityType() == type)
         return e.get();
   }
    return nullptr;
}


int EntityManager::getCountSheepEaten() const { return sheepEaten; }


int EntityManager::getCountDovaEaten() const { return dovaEaten; }
