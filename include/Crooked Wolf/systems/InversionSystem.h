#pragma once

// Данные текущего состояния системы инверсии:
struct InversionState {
   // Ось, которая впоследствии будет инвертирована:
   enum class Axis { 
      None,       // Инверсия ещё не выбрана.
      Horizontal, // Инвертируется Х.
      Vertical    // Инвертируется Y.
   };

   // Текущая фаза управления:
   enum class Phase { 
      Normal,    // Фаза между инверсиями.
      Warning,   // Предупреждение перед инверсией.
   };

   // Какая ось сейчас будет переключена.
   Axis axis = Axis::None;
   // Что сейчас происходит с системой.
   Phase phase = Phase::Normal;

   bool invertX = false, invertY = false;    // Текущее состояние осей (инвертированы или нет).

   float timer = 0.f;      // Таймер текущей фазы.
   float interval = 0.f;   // Время до следующего предупреждения.
};


class InversionSystem {
private:
   InversionState state;
   float warningDuration = 2.5f;

   void startWarning();
   void startInversion();

   // Сброс одного цикла.
   void resetCycle();

   // Генерирует случайное значение для интервала между фазами системы.
   void randomInterval();

public:
   InversionSystem();

   void update(float dt);

   const InversionState& getState() const;

   // Полный сброс системы.
   void reset();
};
