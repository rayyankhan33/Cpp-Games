#ifndef PROFILEMENU_H
#define PROFILEMENU_H

#include <SFML/Graphics.hpp>
#include "Player.h"

class ProfileMenu {
public:
    ProfileMenu(sf::RenderWindow& window);
    // Show the profile of 'me'; returns when user presses Esc
    void show(const Player& me);

private:
    sf::RenderWindow& m_win;
    sf::Font          m_font;
    sf::Text          m_lines[4];
};

#endif // PROFILEMENU_H
