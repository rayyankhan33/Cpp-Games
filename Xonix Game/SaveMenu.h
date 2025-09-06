#ifndef SAVEMENU_H
#define SAVEMENU_H

#include <SFML/Graphics.hpp>
#include "Player.h"
#include "SaveLoad.h"

class SaveMenu {
public:
    // Match main.cpp: takes window + your SaveLoad instance
    SaveMenu(sf::RenderWindow& window, SaveLoad& sl);

    // Show/save the given player
    void show(Player* me);

private:
    sf::RenderWindow& m_window;
    SaveLoad& m_saver;
};

#endif // SAVEMENU_H
