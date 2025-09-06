#include "InventoryMenu.h"
#include <stdexcept>

InventoryMenu::InventoryMenu(sf::RenderWindow& win, Inventory& inv)
    : m_win(win), m_inv(inv), m_count(0), m_sel(0)
{
    if (!m_font.loadFromFile("arial.ttf"))
        throw std::runtime_error("arial.ttf missing");

    flatten(m_inv.getRoot());
}

void InventoryMenu::flatten(ThemeNode* node) {
    if (!node || m_count >= MAX_THEMES) return;
    flatten(node->left);
    m_list[m_count++] = node;
    flatten(node->right);
}

void InventoryMenu::updateColors() {
    // no-op: color set per-item in show()
}

void InventoryMenu::show() {
    while (m_win.isOpen()) {
        sf::Event e;
        while (m_win.pollEvent(e)) {
            if (e.type == sf::Event::KeyPressed) {
                if (e.key.code == sf::Keyboard::Up)
                    m_sel = (m_sel > 0 ? m_sel - 1 : m_count - 1);
                else if (e.key.code == sf::Keyboard::Down)
                    m_sel = (m_sel + 1) % m_count;
                else if (e.key.code == sf::Keyboard::Escape)
                    return;
            }
        }
        m_win.clear(sf::Color(20, 20, 50));
        for (int i = 0; i < m_count; ++i) {
            sf::Text t(m_list[i]->name, m_font, 24);
            t.setPosition(50.f, 80.f + i * 30.f);
            t.setFillColor(i == m_sel ? sf::Color::Cyan : sf::Color::White);
            m_win.draw(t);
        }
        m_win.display();
    }
}
