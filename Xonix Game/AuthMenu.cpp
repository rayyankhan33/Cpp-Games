#include "AuthMenu.h"
#include <iostream>

AuthMenu::AuthMenu(sf::RenderWindow& window)
    : m_window(window)
    , m_auth("credentials.txt")
{
    m_font.loadFromFile("arial.ttf");

    // Title
    m_title.setFont(m_font);
    m_title.setString("Login / Register");
    m_title.setCharacterSize(36);
    m_title.setPosition(100.f, 50.f);
    m_title.setFillColor(sf::Color::White);

    // Labels & input boxes
    const char* labels[2] = { "Username:", "Password:" };
    for (int i = 0; i < 2; ++i) {
        m_label[i].setFont(m_font);
        m_label[i].setString(labels[i]);
        m_label[i].setCharacterSize(24);
        m_label[i].setPosition(80.f, 150.f + i * 80.f);
        m_label[i].setFillColor(sf::Color::White);

        m_box[i].setSize({ 300.f, 32.f });
        m_box[i].setPosition(200.f, 150.f + i * 80.f);
        m_box[i].setFillColor(sf::Color(50, 50, 80));

        m_inputText[i].setFont(m_font);
        m_inputText[i].setCharacterSize(24);
        m_inputText[i].setPosition(205.f, 150.f + i * 80.f);
        m_inputText[i].setFillColor(sf::Color::White);
    }

    // Buttons
    const char* bt[2] = { "Login", "Register" };
    for (int i = 0; i < 2; ++i) {
        m_button[i].setFont(m_font);
        m_button[i].setString(bt[i]);
        m_button[i].setCharacterSize(28);
        m_button[i].setPosition(140.f + i * 160.f, 320.f);
        m_button[i].setFillColor(sf::Color::White);
    }
}

void AuthMenu::show(Player*& me, FriendsManager& fm, Matchmaking& mm) {
    m_selected = 0;
    m_input[0].clear();
    m_input[1].clear();

    while (m_window.isOpen()) {
        sf::Event e;
        while (m_window.pollEvent(e)) {
            if (e.type == sf::Event::Closed) return;
            if (e.type == sf::Event::KeyPressed) handleKey(e.key);
            if (e.type == sf::Event::TextEntered && m_selected < 2)
                handleText(e.text);
        }

        m_inputText[0].setString(m_input[0]);
        m_inputText[1].setString(std::string(m_input[1].size(), '*'));

        draw();

        if ((m_selected == 2 || m_selected == 3) &&
            sf::Keyboard::isKeyPressed(sf::Keyboard::Enter)) {
            bool ok = (m_selected == 2)
                ? attemptLogin(m_input[0], m_input[1])
                : attemptRegister(m_input[0], m_input[1]);
            if (ok) {
                me = new Player(m_input[0]);
                return;
            }
            m_input[1].clear();
        }
    }
}

void AuthMenu::handleKey(sf::Event::KeyEvent& k) {
    if (k.code == sf::Keyboard::Up)
        m_selected = (m_selected + 3) % 4;
    else if (k.code == sf::Keyboard::Down)
        m_selected = (m_selected + 1) % 4;
    else if (k.code == sf::Keyboard::Enter && m_selected < 2)
        m_selected = (m_selected + 1) % 4;
}

void AuthMenu::handleText(sf::Event::TextEvent& t) {
    if (t.unicode == '\b') {
        if (!m_input[m_selected].empty())
            m_input[m_selected].pop_back();
    }
    else if (t.unicode >= 32 && t.unicode < 127) {
        m_input[m_selected].push_back(static_cast<char>(t.unicode));
    }
}

bool AuthMenu::attemptLogin(const std::string& u, const std::string& p) {
    if (m_auth.loginUser(u.c_str(), p.c_str())) {
        std::cout << "Login succeeded\n";
        return true;
    }
    std::cout << "Login failed\n";
    return false;
}

bool AuthMenu::attemptRegister(const std::string& u, const std::string& p) {
    if (m_auth.registerUser(u.c_str(), p.c_str(), "", "")) {
        std::cout << "Registration succeeded\n";
        return true;
    }
    std::cout << "Registration failed\n";
    return false;
}

void AuthMenu::draw() {
    m_window.clear(sf::Color(10, 10, 40));
    m_window.draw(m_title);

    for (int i = 0; i < 2; ++i) {
        m_box[i].setOutlineThickness(m_selected == i ? 2.f : 0.f);
        m_box[i].setOutlineColor(sf::Color::Yellow);
        m_window.draw(m_label[i]);
        m_window.draw(m_box[i]);
        m_window.draw(m_inputText[i]);
    }

    for (int i = 0; i < 2; ++i) {
        m_button[i].setFillColor(
            m_selected == i + 2 ? sf::Color::Yellow : sf::Color::White
        );
        m_window.draw(m_button[i]);
    }

    m_window.display();
}
