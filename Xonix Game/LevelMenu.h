#ifndef LEVELMENU_H
#define LEVELMENU_H

#include <SFML/Graphics.hpp>

class LevelMenu {
public:
    LevelMenu(sf::RenderWindow& window);
    // returns 1=Easy,2=Medium,3=Hard
    int show();

private:
    sf::RenderWindow& m_win;
    sf::Font          m_font;
    sf::Text          m_opts[3];
    int               m_sel;
    void updateColors();
};

#endif // LEVELMENU_H
