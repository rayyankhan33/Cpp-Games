#include "MultiplayerMenu.h"
#include <sstream>

MultiplayerMenu::MultiplayerMenu(sf::RenderWindow& win)
    : m_win(win)
{
    m_font.loadFromFile("arial.ttf");
    for (int i = 0; i < 3; ++i) {
        m_lines[i].setFont(m_font);
        m_lines[i].setCharacterSize(24);
        m_lines[i].setPosition(50.f, 80.f + i * 40.f);
    }
}

void MultiplayerMenu::show(Player* p1, Player* p2) {
    std::ostringstream os;
    os << "Player 1: " << (p1 ? p1->getUsername() : "None");
    m_lines[0].setString(os.str());
    os.str(""); os.clear();
    os << "Player 2: " << (p2 ? p2->getUsername() : "None");
    m_lines[1].setString(os.str());
    m_lines[2].setString("Press Esc to return");

    while (m_win.isOpen()) {
        sf::Event e;
        while (m_win.pollEvent(e)) {
            if (e.type == sf::Event::KeyPressed &&
                e.key.code == sf::Keyboard::Escape)
                return;
        }
        m_win.clear(sf::Color(10, 40, 10));
        for (int i = 0; i < 3; ++i)
            m_win.draw(m_lines[i]);
        m_win.display();
    }
}
