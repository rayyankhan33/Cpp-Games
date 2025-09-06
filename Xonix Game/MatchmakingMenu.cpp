#include "MatchmakingMenu.h"
#include <sstream>

MatchmakingMenu::MatchmakingMenu(sf::RenderWindow& win, Matchmaking& mq)
    : m_win(win), m_mq(mq)
{
    m_font.loadFromFile("arial.ttf");
    m_txt.setFont(m_font);
    m_txt.setCharacterSize(24);
    m_txt.setPosition(50.f, 50.f);
}

void MatchmakingMenu::show() {
    while (m_win.isOpen()) {
        sf::Event e;
        while (m_win.pollEvent(e)) {
            if (e.type == sf::Event::KeyPressed &&
                e.key.code == sf::Keyboard::Escape)
                return;
        }
        std::ostringstream os;
        os << "Players waiting: " << m_mq.size()
            << "   (Esc to return)";
        m_txt.setString(os.str());

        m_win.clear(sf::Color(40, 10, 10));
        m_win.draw(m_txt);
        m_win.display();
    }
}
