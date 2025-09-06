#ifndef FRIENDSMENU_H
#define FRIENDSMENU_H

#include <SFML/Graphics.hpp>
#include "FriendsManager.h"

class FriendsMenu {
public:
    FriendsMenu(sf::RenderWindow& window, FriendsManager& fm);
    void show(const std::string& user);

private:
    sf::RenderWindow& m_win;
    sf::Font          m_font;
    sf::Text          m_opts[3];
    int               m_sel;
    FriendsManager& m_fm;

    void updateColors();
    std::string inputBox(const std::string& prompt);
};

#endif // FRIENDSMENU_H
