#include "MainMenu.h"
#include <stdexcept>

MainMenu::MainMenu(sf::RenderWindow& win)
    : m_win(win)
    , m_sel(0)
{
    if (!m_font.loadFromFile("arial.ttf"))
        throw std::runtime_error("Could not load arial.ttf");

    const char* labels[11] = {
        "Login / Register",
        "Start Game",
        "Multiplayer Mode",
        "Select Level",
        "Leaderboard",
        "Save / Load",
        "Friends",
        "Profile",
        "Inventory",
        "Matchmaking",
        "Exit"
    };

    const unsigned sz = 28;
    float y0 = 80.f;
    for (int i = 0; i < 11; ++i) {
        m_txt[i].setFont(m_font);
        m_txt[i].setString(labels[i]);
        m_txt[i].setCharacterSize(sz);
        float x = (m_win.getSize().x - m_txt[i].getGlobalBounds().width) / 2;
        float y = y0 + i * (sz + 15.f);
        m_txt[i].setPosition(x, y);
    }
    updateColors();
}

void MainMenu::updateColors() {
    for (int i = 0; i < 11; ++i)
        m_txt[i].setFillColor(i == m_sel ? sf::Color::Yellow : sf::Color::White);
}

MainMenu::Option MainMenu::show() {
    while (m_win.isOpen()) {
        sf::Event e;
        while (m_win.pollEvent(e)) {
            if (e.type == sf::Event::Closed)
                return Exit;
            if (e.type == sf::Event::KeyPressed) {
                if (e.key.code == sf::Keyboard::Up)
                    m_sel = (m_sel + 10) % 11, updateColors();
                else if (e.key.code == sf::Keyboard::Down)
                    m_sel = (m_sel + 1) % 11, updateColors();
                else if (e.key.code == sf::Keyboard::Enter)
                    return static_cast<Option>(m_sel + 1);
            }
        }
        m_win.clear(sf::Color(10, 10, 50));
        for (int i = 0; i < 11; ++i)
            m_win.draw(m_txt[i]);
        m_win.display();
    }
    return Exit;
}
