#ifndef GAMESESSION_H
#define GAMESESSION_H

#include <SFML/Graphics.hpp>
#include "Player.h"
#include "ScoreManager.h"

class GameSession {
public:
    // Board dimensions
    static const int M = 25;
    static const int N = 40;
    static const int ts = 18;

    // ctor takes your logged‐in player and the level (1=Easy,2=Medium,3=Hard)
    GameSession(Player& player, int level);
    void run();

private:
    Player& m_player;
    sf::RenderWindow m_win;

    int grid[M][N];

    // player position & movement
    int x, y, dx, dy;
    bool Game;           // true=running, false=game‐over
    float timer, delay;  // controls trail placement speed

    // enemies
    struct Enemy {
        int x, y, dx, dy;
        Enemy() = default;
        Enemy(int speed);
        void move(int g[][N]);
    };
    Enemy enemies[10];
    int enemyCount;
    int m_speedRange;

    // scoring & powerups
    ScoreManager m_scoreManager;

    // graphics
    sf::Texture t1, t2, t3;
    sf::Sprite  sTile, sGame, sEnemy;
    sf::Clock   clock;

    // helpers
    void init();               // one‐time load + grid + spawn
    void loadTextures();
    void initGrid();           // zero interior + draw 1‐cell border
    void processEvents();
    void updateState();
    void renderFrame();
    void drop(int yy, int xx);
};

#endif // GAMESESSION_H
