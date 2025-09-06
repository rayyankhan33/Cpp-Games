#include "SaveMenu.h"
#include <iostream>

SaveMenu::SaveMenu(sf::RenderWindow& window, SaveLoad& sl)
    : m_window(window), m_saver(sl)
{
}

void SaveMenu::show(Player* me) {

    std::cout << "Saving game for player: " << me->getUsername() << "\n";
    std::cout << "Current score: " << me->getCurrentScore()
        << ", High score: " << me->getHighScore() << "\n";

    m_saver.saveGame(me->getUsername(), me->getCurrentScore());
    std::cout << " Game saved via SaveLoad::saveGame()\n";
}
