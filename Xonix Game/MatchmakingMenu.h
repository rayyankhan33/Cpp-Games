#ifndef MATCHMAKINGMENU_H
#define MATCHMAKINGMENU_H

#include <SFML/Graphics.hpp>
#include "Matchmaking.h"

class MatchmakingMenu {
public:
    MatchmakingMenu(sf::RenderWindow& window, Matchmaking& mq);
    void show();  // Esc to exit

private:
    sf::RenderWindow& m_win;
    sf::Font          m_font;
    Matchmaking& m_mq;
    sf::Text          m_txt;
};

#endif // MATCHMAKINGMENU_H
