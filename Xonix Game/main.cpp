// File: main.cpp

#include <SFML/Graphics.hpp>
#include "Utils.h"
#include "AuthMenu.h"
#include "MainMenu.h"
#include "LevelMenu.h"
#include "LeaderboardMenu.h"
#include "SaveLoad.h"
#include "SaveMenu.h"
#include "FriendsManager.h"
#include "Matchmaking.h"
#include "Inventory.h"
#include "GameSession.h"
#include "Player.h"

int main()
{
    // Create the window
    sf::RenderWindow window(sf::VideoMode(800, 600), "Xonix Game");
    window.setFramerateLimit(60);

    // Seed RNG for enemy directions
    Utils::initRandom();

    // Menus & managers
    AuthMenu        auth(window);
    MainMenu        menu(window);
    LevelMenu       lvl(window);
    LeaderboardMenu lb(window);
    SaveLoad        sl;                // handles file I/O for saves
    SaveMenu        sv(window, sl);    // GUI-stub save dialog
    FriendsManager  fm;                // your friend system
    Matchmaking     mm;                // your matchmaking queue
    Inventory       inv;               // your theme inventory

    // Initialize some themes
    inv.insert(1, "Blue", "Cool blue theme");
    inv.insert(2, "Red", "Fiery red theme");

    // Pointer to current player (null until login)
    Player* me = nullptr;

    // Default difficulty = Medium
    int currentDifficulty = 2;

    bool running = true;
    while (running && window.isOpen())
    {
        // Show main menu and get the user's choice
        window.clear();
        int choice = menu.show();

        switch (choice)
        {
        case 1:  // Start Game
            if (me)
            {
                GameSession session(*me, currentDifficulty);
                session.run();
            }
            else
            {
                auth.show(me, fm, mm);
            }
            break;

        case 2:  // Select Level
            currentDifficulty = lvl.show();
            break;

        case 3:  // Leaderboard
            lb.show();
            break;

        case 4:  // Login / Register
            auth.show(me, fm, mm);
            break;

        case 5:  // Exit
            running = false;
            break;

        default:
            running = false;
            break;
        }
    }

    delete me;
    return 0;
}
