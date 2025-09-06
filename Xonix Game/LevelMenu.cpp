#include "LevelMenu.h"
#include <stdexcept>

LevelMenu::LevelMenu(sf::RenderWindow& win)
    : m_win(win)
    , m_sel(1)
{
    if (!m_font.loadFromFile("arial.ttf"))
        throw std::runtime_error("arial.ttf missing");

    const char* labels[3] = { "Easy","Medium","Hard" };
    const unsigned sz = 28;
    float y0 = 180.f;
    for (int i = 0; i < 3; ++i) {
        m_opts[i].setFont(m_font);
        m_opts[i].setString(labels[i]);
        m_opts[i].setCharacterSize(sz);
        float x = (m_win.getSize().x - m_opts[i].getGlobalBounds().width) / 2;
        float y = y0 + i * (sz + 15.f);
        m_opts[i].setPosition(x, y);
    }
    updateColors();
}

void LevelMenu::updateColors() {
    for (int i = 0; i < 3; ++i)
        m_opts[i].setFillColor(i == m_sel ? sf::Color::Cyan : sf::Color::White);
}

int LevelMenu::show() {
    while (m_win.isOpen()) {
        sf::Event e;
        while (m_win.pollEvent(e)) {
            if (e.type == sf::Event::Closed) return 2;
            if (e.type == sf::Event::KeyPressed) {
                if (e.key.code == sf::Keyboard::Up)
                    m_sel = (m_sel + 2) % 3, updateColors();
                else if (e.key.code == sf::Keyboard::Down)
                    m_sel = (m_sel + 1) % 3, updateColors();
                else if (e.key.code == sf::Keyboard::Enter)
                    return m_sel + 1;
            }
        }
        m_win.clear(sf::Color(20, 20, 70));
        for (int i = 0; i < 3; ++i)
            m_win.draw(m_opts[i]);
        m_win.display();
    }
    return 2;
}
