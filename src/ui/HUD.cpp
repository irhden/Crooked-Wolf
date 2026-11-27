#include "Crooked Wolf/ui/HUD.h"
#include "Crooked Wolf/entities/Player.h"
#include <sstream>
#include <iomanip>

HUD::HUD(const sf::Font& font) {
   setupBars();
   setupText(font);
   setupInversionIndicator();   // Индикатор инверсии.
}


void HUD::update(const Player& player, const InversionState& inversionState, float gameTime) {
   // Получаем текущий процент здоровья и сытости:
   float hpPercent = player.getHealth() / player.getMaxHealth();
   float satPercent = player.getSatiety() / player.getMaxSatiety();

   // Установка значений для шкалы сытости и здоровья:
   healthBar.setValueX(hpPercent);
   satietyBar.setValueX(satPercent);

   // Текст (значения) для шкалы здоровья:
   healthText.setString(
      std::to_string((int)player.getHealth()) + "/" +
      std::to_string((int)player.getMaxHealth())
   );

   // Текст (значения) для шкалы сытости:
   satietyText.setString(
      std::to_string((int)player.getSatiety()) + "/" +
      std::to_string((int)player.getMaxSatiety())
   );

   // Время:
   timeText.setString(formatTime(gameTime));

   // Обновляем индикатор инверсии:
   updateInversionIndicator(inversionState);
}


void HUD::render(sf::RenderWindow& window) {
   // Шкала здоровья:
   healthBar.draw(window);
   window.draw(healthText);

   // Шкала сытости:
   satietyBar.draw(window);
   window.draw(satietyText);

   // Время:
   window.draw(timeText);

   // Индикатор инверсии:
   window.draw(horizontalArrow);
   window.draw(verticalArrow);
}


//bool HUD::loadFont(const std::string& path) {
//   return font.loadFromFile("assets/fonts/" + path);
//}


std::string HUD::formatTime(float timeSeconds) {
   int minutes = (int)(timeSeconds / 60);
   int seconds = (int)timeSeconds % 60;      // Остаток секунд.
   int ms = (int)((timeSeconds - (int)timeSeconds) * 100);  // Милисекунды.

   // Строковый поток для удобного форматирования в формате (мм:сс.сс)
   std::ostringstream ss;
   ss << std::setfill('0')                // Заполнение пустых мест нулями.
      << std::setw(2) << minutes << ":"   // 2 символа для минут
      << std::setw(2) << seconds << "."   // 2 символа для секунд.
      << std::setw(2) << ms;              // 2 символа для сотых.

   return ss.str();
}


void HUD::setupBars() {
   // Значения для интерфейса:
   sf::Vector2f barSize = { 200.f, 20.f };      // Размер шкалы.
   sf::Color colorBg(50, 50, 50);               // Цвет заднего фона у шкалы.
   sf::Vector2f healthBarPos = { 20.f, 20.f };  // Расположение на экране шкалы здоровья.
   sf::Vector2f satietyBarPos = { 20.f, 50.f }; // Расположение на экране шкалы сытости.

   healthBar.init(barSize, healthBarPos, colorBg, sf::Color::Red);
   satietyBar.init(barSize, satietyBarPos, colorBg, sf::Color::Blue);
}


void HUD::setupText(const sf::Font& font) {
   // Размер шрифта:
   int characterSize = 16, timeCharacterSize = 28;

   // Текст для бара здоровья:
   healthText.setFont(font);
   healthText.setCharacterSize(characterSize);
   healthText.setPosition(25.f, 20.f);
   healthText.setFillColor(sf::Color::White);

   // Текст для бара сытости:
   satietyText.setFont(font);
   satietyText.setCharacterSize(characterSize);
   satietyText.setPosition(25.f, 50.f);
   satietyText.setFillColor(sf::Color::White);

   // Таймер (игровое время):
   timeText.setFont(font);
   timeText.setCharacterSize(timeCharacterSize);
   timeText.setPosition(25.f, 80.f);
   timeText.setFillColor(sf::Color::Black);
}


void HUD::setupInversionIndicator() {
   // ГОРИЗОНТАЛЬНАЯ СТРЕЛКА:
   horizontalArrow.setPointCount(10);     // Количество граней.

   horizontalArrow.setPoint(0, { 0.f, 15.f });    // Левый кончик.
   horizontalArrow.setPoint(1, { 15.f, 0.f });    // Верх левого наконечника.
   horizontalArrow.setPoint(2, { 15.f, 10.f });   // Внутрь.
   horizontalArrow.setPoint(3, { 105.f, 10.f });  // Верх правой части.
   horizontalArrow.setPoint(4, { 105.f, 0.f });  // Верх правого наконечника.

   horizontalArrow.setPoint(5, { 120.f, 15.f });  // Правый кончик.

   horizontalArrow.setPoint(6, { 105.f, 30.f });  // Низ правого наконечника.
   horizontalArrow.setPoint(7, { 105.f, 20.f });  // Внутрь.
   horizontalArrow.setPoint(8, { 15.f, 20.f });   // Низ левой части.
   horizontalArrow.setPoint(9, { 15.f, 30.f });   // Низ левого наконечника.

   // Установка позиции и цвета:
   horizontalArrow.setPosition(15.f, 175.f);
   horizontalArrow.setFillColor(sf::Color(120, 120, 120));


   // ВЕРТИКАЛЬНАЯ СТРЕЛКА:
   verticalArrow.setPointCount(10);    // Количество граней.

   verticalArrow.setPoint(0, { 15.f, 0.f });    // Верхний кончик.
   verticalArrow.setPoint(1, { 0.f, 15.f });    // Левый верхнего наконечника.
   verticalArrow.setPoint(2, { 10.f, 15.f });   // Внутрь.
   verticalArrow.setPoint(3, { 10.f, 105.f }); // Левая сторона.
   verticalArrow.setPoint(4, { 0.f, 105.f });   // Левый нижнего наконечника.

   verticalArrow.setPoint(5, { 15.f, 120.f });  // Нижний кончик.

   verticalArrow.setPoint(6, { 30.f, 105.f });  // Правый нижнего наконечника.
   verticalArrow.setPoint(7, { 20.f, 105.f });  // Внутрь.
   verticalArrow.setPoint(8, { 20.f, 15.f });   // Правая сторона.
   verticalArrow.setPoint(9, { 30.f, 15.f });   // Правый верхнего наконечника.

   // Установка позиции и цвета:
   verticalArrow.setPosition(60.f, 130.f);
   verticalArrow.setFillColor(sf::Color(120, 120, 120));
}


void HUD::updateInversionIndicator(const InversionState& state) {
   sf::Color normalColor(120, 120, 120);  // Серый цвет (Обычное состояние индикатора).
   sf::Color warningColor(255, 200, 0);   // Жёлтый цвет (Предупреждающее состояние индикатора).
   sf::Color invertedColor(255, 0, 0);    // Красный цвет. (Инверсивное состояние индикатора).

   // Во время Warning подсвечиваем ось, которая будет инвертирована:
   if (state.phase == InversionState::Phase::Warning) {
      if (state.axis == InversionState::Axis::Horizontal) {
         horizontalArrow.setFillColor(warningColor);
      }
      else if (state.axis == InversionState::Axis::Vertical) {
         verticalArrow.setFillColor(warningColor);
      }
      return;
   }

   // Если ось X инвертирована, то подсвечиваем её, коли нет, оставляем обычным цветом:
   if (state.invertX) {
      horizontalArrow.setFillColor(invertedColor);
   }
   else {
      horizontalArrow.setFillColor(normalColor);
   }

   // Если ось Y инвертирована, то подсвечиваем её, коли нет, оставляем обычным цветом:
   if (state.invertY) {
      verticalArrow.setFillColor(invertedColor);
   }
   else {
      verticalArrow.setFillColor(normalColor);
   }
}
