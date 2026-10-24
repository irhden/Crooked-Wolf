#include "Crooked Wolf/ui/PauseOverlay.h"

PauseOverlay::PauseOverlay(sf::RenderWindow& window) : m_window(window) {
   overlay.setSize(sf::Vector2f(window.getSize()));   // Расстягиваем оверлей Паузы на весь экран.
   overlay.setFillColor(sf::Color(0, 0, 0, 200));     // Затемнение экрана, для четкости оверлея.
   float centerScreen = (window.getSize().x / 2) - 100;  // Центр экрана для центрирования текста и кнопок.

   // Заголовок оверлея паузы:
   title.setFont(font);
   title.setString("PAUSE");
   title.setCharacterSize(72);
   title.setFillColor(sf::Color::White);
   title.setPosition(centerScreen, 250);

   // Кнопка Продолжить:
   btnContinue.setFont(font);
   btnContinue.setString("CONTINUE");
   btnContinue.setCharacterSize(40);
   btnContinue.setFillColor(sf::Color::White);
   btnContinue.setPosition(centerScreen, 350);

   // Кнопка Выйти:
   btnExit.setFont(font);
   btnExit.setString("EXIT");
   btnExit.setCharacterSize(40);
   btnExit.setFillColor(sf::Color::White);
   btnExit.setPosition(centerScreen, 420);
}


void PauseOverlay::handleEvent(const sf::Event& event) {
   // Если это не нажатие на ЛКМ то закрываем функцию:
   if (event.type != sf::Event::MouseButtonPressed
      && event.mouseButton.button != sf::Mouse::Left)
      return;

   // Получаем координаты мыши в момент нажатия клавиши:
   sf::Vector2f mouse = m_window.mapPixelToCoords(
      { event.mouseButton.x, event.mouseButton.y }
   );

   // Если нажатие было на территории кнопки Продолжить:
   if (btnContinue.getGlobalBounds().contains(mouse)) {
      m_continue = true;
   }

   // Если нажатие было на территории кнопки Выйти:
   if (btnExit.getGlobalBounds().contains(mouse)) {
      m_exit = true;
   }
}


void PauseOverlay::update() {
   sf::Vector2f mouse = m_window.mapPixelToCoords(
      sf::Mouse::getPosition(m_window)
   );

   updateButton(btnContinue, mouse);
   updateButton(btnExit, mouse);
}


void PauseOverlay::render(sf::RenderWindow& window) {
   window.draw(overlay);
   window.draw(title);
   window.draw(btnContinue);
   window.draw(btnExit);
}


bool PauseOverlay::wantsContinue() const { return m_continue; }


bool PauseOverlay::wantsExit() const { return m_exit; }


void PauseOverlay::reset() {
   m_continue = false;
   m_exit = false;
}


void PauseOverlay::updateButton(sf::Text& button, const sf::Vector2f& mouse) {
   // Когда курсор наведён на кнопку:
   if (button.getGlobalBounds().contains(mouse)) {
      button.setFillColor(sf::Color::Green);
   }
   // Когда курсор НЕ наведён на кнопку (обычное состояние кнопки):
   else {
      button.setFillColor(sf::Color::White);
   }
}


bool PauseOverlay::loadFont(const std::string& path) {
   return font.loadFromFile("assets/fonts/" + path);
}

