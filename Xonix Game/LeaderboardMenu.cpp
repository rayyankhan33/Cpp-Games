#include "LeaderboardMenu.h"
#include <sstream>

LeaderboardMenu::LeaderboardMenu(sf::RenderWindow& win)
    : m_win(win)
    , m_lb(*new Leaderboard())
{
    if (!m_font.loadFromFile("arial.ttf"))
        throw std::runtime_error("arial.ttf missing");
    m_title.setFont(m_font);
    m_title.setCharacterSize(32);
    m_title.setString("Leaderboard (Esc to exit)");
    m_title.setPosition(50.f, 30.f);
}

void LeaderboardMenu::show() {
    while (m_win.isOpen()) {
        sf::Event e;
        while (m_win.pollEvent(e)) {
            if (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::Escape)
                return;
        }
        m_win.clear(sf::Color(0, 0, 0));
        m_win.draw(m_title);

        // draw top 10
        std::ostringstream os;
        for (int i = 0; i < 10; ++i) {
            // you can fetch via a Leaderboard::getEntry(i) if implemented
            os.str(""); os.clear();
            os << (i + 1) << ". [ID] : [PTS]";
            sf::Text line(os.str(), m_font, 24);
            line.setPosition(50.f, 80.f + i * 30.f);
            m_win.draw(line);
        }
        m_win.display();
    }
}
