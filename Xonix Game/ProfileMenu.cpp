#include "ProfileMenu.h"
#include <sstream>

ProfileMenu::ProfileMenu(sf::RenderWindow& win)
    : m_win(win)
{
    m_font.loadFromFile("arial.ttf");
    for (int i = 0; i < 4; ++i) {
        m_lines[i].setFont(m_font);
        m_lines[i].setCharacterSize(24);
        m_lines[i].setPosition(50.f, 80.f + i * 40.f);
    }
}

void ProfileMenu::show(const Player& me) {
    std::ostringstream os;
    os << "Username: " << me.getUsername();
    m_lines[0].setString(os.str());
    os.str(""); os.clear();
    os << "Player ID: " << me.getPlayerID();
    m_lines[1].setString(os.str());
    os.str(""); os.clear();
    os << "Points: " << me.getTotalPoints();
    m_lines[2].setString(os.str());
    os.str(""); os.clear();
    os << "Wins/Losses: " << me.getWins() << "/" << me.getLosses();
    m_lines[3].setString(os.str());

    while (m_win.isOpen()) {
        sf::Event e;
        while (m_win.pollEvent(e)) {
            if (e.type == sf::Event::KeyPressed &&
                e.key.code == sf::Keyboard::Escape)
                return;
        }
        m_win.clear(sf::Color(30, 30, 30));
        for (int i = 0; i < 4; ++i)
            m_win.draw(m_lines[i]);
        m_win.display();
    }
}
