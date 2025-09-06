#ifndef MULTIPLAYERMENU_H
#define MULTIPLAYERMENU_H

#include <SFML/Graphics.hpp>
#include "Player.h"

class MultiplayerMenu {
public:
    MultiplayerMenu(sf::RenderWindow& window);
    // Pass pointers for Player1 & Player2 (nullptr if not joined)
    void show(Player* p1, Player* p2);

private:
    sf::RenderWindow& m_win;
    sf::Font          m_font;
    sf::Text          m_lines[3];
};

#endif // MULTIPLAYERMENU_H
