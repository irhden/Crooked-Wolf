#pragma once
#include "Crooked Wolf/ui/Overlay.h"

class PauseOverlay : public Overlay {
public:
   PauseOverlay(sf::RenderWindow& window, const sf::Font& font);

   bool wantsContinue();
   bool wantsExit();

private:
   int btnContinue = 0;    // Хранит номер индекса в векторе Buttons, указывающий на кнопку "Continue".
   int btnExit = 0;        // Хранит номер индекса в векторе Buttons, указывающий на кнопку "Exit".
};
