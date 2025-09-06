#ifndef LEADERBOARDMENU_H
#define LEADERBOARDMENU_H

#include <SFML/Graphics.hpp>
#include "Leaderboard.h"

class LeaderboardMenu {
public:
    LeaderboardMenu(sf::RenderWindow& window);
    void show();

private:
    sf::RenderWindow& m_win;
    sf::Font          m_font;
    Leaderboard& m_lb;
    sf::Text          m_title;
};

#endif // LEADERBOARDMENU_H
