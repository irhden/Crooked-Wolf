#include "Crooked Wolf/ui/PauseOverlay.h"

PauseOverlay::PauseOverlay(sf::RenderWindow& window, const sf::Font& font)
   : Overlay(window, font, "PAUSE", sf::Color(0, 0, 0, 200))
{
   btnContinue = addButton("CONTINUE", 40, sf::Color::White, sf::Color::Green, { centerScreen, 350 });
   btnExit = addButton("EXIT", 40, sf::Color::White, sf::Color::Green, { centerScreen, 420 });
}

bool PauseOverlay::wantsContinue() { return buttons[btnContinue].isPressed(); }


bool PauseOverlay::wantsExit() { return buttons[btnExit].isPressed(); }
