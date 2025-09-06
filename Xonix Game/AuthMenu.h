#ifndef AUTHMENU_H
#define AUTHMENU_H

#include <SFML/Graphics.hpp>
#include "AuthManager.h"
#include "Player.h"
#include "FriendsManager.h"
#include "Matchmaking.h"

class AuthMenu {
public:
    AuthMenu(sf::RenderWindow& window);
    // Only one public entry point now:
    void show(Player*& me, FriendsManager& fm, Matchmaking& mm);

private:
    sf::RenderWindow& m_window;
    AuthManager       m_auth;
    sf::Font          m_font;

    sf::Text          m_title;
    sf::Text          m_label[2];
    std::string       m_input[2];
    sf::Text          m_inputText[2];
    sf::RectangleShape m_box[2];
    sf::Text          m_button[2];
    int               m_selected = 0;

    void draw();
    void handleKey(sf::Event::KeyEvent&);
    void handleText(sf::Event::TextEvent&);
    bool attemptLogin(const std::string& u, const std::string& p);
    bool attemptRegister(const std::string& u, const std::string& p);
};

#endif // AUTHMENU_H
