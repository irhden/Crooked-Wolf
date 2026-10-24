#include "Crooked Wolf/systems/InversionSystem.h"
#include <ctime>     // Для rand() и srand().
#include <cstdlib>   // Для time.

InversionSystem::InversionSystem() {
   // Это нужно чтобы исправить проблему с инверсией вначале игры,
   // так как: (interal = 0) и (timer = 0), сразу запускается инверися.
   randomInterval();
}


void InversionSystem::update(float dt) {
	state.timer += dt;

   if (state.phase == InversionState::Phase::Normal) {
      if (state.timer >= state.interval) {
         startWarning();
      }
   }
   else if (state.phase == InversionState::Phase::Warning) {
      if (state.timer >= warningDuration) {
         startInversion();
      }
   }
}


const InversionState& InversionSystem::getState() const { return state; }


void InversionSystem::reset() {
   randomInterval();
   state.timer = 0;

   state.invertX = false;
   state.invertY = false;

   state.phase = InversionState::Phase::Normal;
   state.axis = InversionState::Axis::None;
}


void InversionSystem::startWarning() {
   state.phase = InversionState::Phase::Warning;
   state.timer = 0.f;

   // Случайно выбираем какую из осей инвертировать:
   if (std::rand() % 2 == 0) {
      state.axis = InversionState::Axis::Horizontal;
   }
   else {
      state.axis = InversionState::Axis::Vertical;
   }
}


void InversionSystem::startInversion() {
   // В зависимости от выбора, инвертируем ту или иную ось:
   if (state.axis == InversionState::Axis::Horizontal) {
      state.invertX = !state.invertX;     // Изменяет булевое значение оси на противоположное.
   }
   else if (state.axis == InversionState::Axis::Vertical) {
      state.invertY = !state.invertY;     // Изменяет булевое значение оси на противоположное.
   }

   // Инверсия произошла, начинаем новый цикл ожидания:
   resetCycle();
}


void InversionSystem::resetCycle() {
   state.phase = InversionState::Phase::Normal;
   state.timer = 0.f;
   randomInterval();
}


void InversionSystem::randomInterval() {
   // Время ожидания до следующей инверсии (в секундах):
   state.interval = static_cast<float>(rand() % 5 + 2);   // 2-7
}
