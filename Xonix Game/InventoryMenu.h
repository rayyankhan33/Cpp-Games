#ifndef INVENTORYMENU_H
#define INVENTORYMENU_H

#include <SFML/Graphics.hpp>
#include "Inventory.h"

class InventoryMenu {
public:
    InventoryMenu(sf::RenderWindow& window, Inventory& inv);
    void show();   // returns on Esc

private:
    static const int MAX_THEMES = 100;
    sf::RenderWindow& m_win;
    sf::Font          m_font;
    Inventory& m_inv;
    ThemeNode* m_list[MAX_THEMES];
    int               m_count;
    int               m_sel;

    void flatten(ThemeNode* node);
    void updateColors();
};

#endif // INVENTORYMENU_H
