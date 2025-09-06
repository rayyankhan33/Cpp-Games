#ifndef MAINMENU_H
#define MAINMENU_H

#include <SFML/Graphics.hpp>

class MainMenu {
public:
    enum Option {
        LoginRegister = 1,
        StartGame,
        MultiplayerMode,
        SelectLevel,
        Leaderboard,
        SaveLoad,
        Friends,
        Profile,
        Inventory,
        Matchmaking,
        Exit
    };

    MainMenu(sf::RenderWindow& window);
    Option show();

private:
    sf::RenderWindow& m_win;
    sf::Font          m_font;
    sf::Text          m_txt[11];
    int               m_sel;

    void updateColors();
};

#endif // MAINMENU_H
