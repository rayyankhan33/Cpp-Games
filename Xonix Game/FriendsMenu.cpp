#include "FriendsMenu.h"
#include <stdexcept>

FriendsMenu::FriendsMenu(sf::RenderWindow& win, FriendsManager& fm)
    : m_win(win)
    , m_fm(fm)
    , m_sel(0)
{
    if (!m_font.loadFromFile("arial.ttf"))
        throw std::runtime_error("arial.ttf missing");
    const char* labels[3] = { "View Friends","Add Friend","Back" };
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

void FriendsMenu::updateColors() {
    for (int i = 0; i < 3; ++i)
        m_opts[i].setFillColor(i == m_sel ? sf::Color::Green : sf::Color::White);
}

std::string FriendsMenu::inputBox(const std::string& prompt) {
    std::string text;
    sf::Text label(prompt + ": ", m_font, 24), entry("", m_font, 24);
    label.setPosition(50.f, 400.f);
    entry.setPosition(200.f, 400.f);
    while (m_win.isOpen()) {
        sf::Event e;
        while (m_win.pollEvent(e)) {
            if (e.type == sf::Event::TextEntered) {
                if (e.text.unicode == '\r') return text;
                else if (e.text.unicode == '\b' && !text.empty()) text.pop_back();
                else if (e.text.unicode >= 32 && e.text.unicode < 127)
                    text.push_back((char)e.text.unicode);
            }
        }
        m_win.clear(sf::Color(10, 40, 10));
        entry.setString(text);
        m_win.draw(label);
        m_win.draw(entry);
        m_win.display();
    }
    return text;
}

void FriendsMenu::show(const std::string& user) {
    while (m_win.isOpen()) {
        sf::Event e;
        while (m_win.pollEvent(e)) {
            if (e.type == sf::Event::KeyPressed) {
                if (e.key.code == sf::Keyboard::Up)    m_sel = (m_sel + 2) % 3, updateColors();
                else if (e.key.code == sf::Keyboard::Down) m_sel = (m_sel + 1) % 3, updateColors();
                else if (e.key.code == sf::Keyboard::Enter) {
                    if (m_sel == 2) return;
                    if (m_sel == 0) {
                        m_fm.showFriends(user);
                    }
                    else {
                        std::string who = inputBox("Friend username");
                        m_fm.sendRequest(user, who);
                    }
                }
            }
        }
        m_win.clear(sf::Color(10, 40, 10));
        for (int i = 0; i < 3; ++i)
            m_win.draw(m_opts[i]);
        m_win.display();
    }
}
