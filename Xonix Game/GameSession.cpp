
#include "GameSession.h"
#include "SaveLoad.h"

#include <SFML/Graphics.hpp>
#include <iostream>
#include <filesystem>
#include <ctime>
#include <cstdlib>

namespace fs = std::filesystem;

//
//
GameSession::Enemy::Enemy(int speed)
{
    x = 300;  y = 300;
    do { dx = (std::rand() % (2 * speed + 1)) - speed; } while (dx == 0);
    do { dy = (std::rand() % (2 * speed + 1)) - speed; } while (dy == 0);
}

void GameSession::Enemy::move(int g[][N]) {
    x += dx;
    if (g[y / ts][x / ts] == 1) { dx = -dx; x += dx; }
    y += dy;
    if (g[y / ts][x / ts] == 1) { dy = -dy; y += dy; }
}

//
//
GameSession::GameSession(Player& player, int level)
    : m_player(player)
    , m_win({ N * ts, M * ts }, "Xonix")
    , x(10), y(0), dx(0), dy(0), Game(true), timer(0.f)
    , enemyCount(level * 2), m_speedRange(level * 2)
    , delay(level == 1 ? 0.12f : level == 2 ? 0.07f : 0.04f)
    , m_scoreManager(player)
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    init();
}

//
//
void GameSession::init() {
    loadTextures();
    initGrid();
    for (int i = 0; i < enemyCount; ++i)
        enemies[i] = Enemy(m_speedRange);
}

void GameSession::loadTextures() {
    auto cwd = fs::current_path();
    std::cout << "Working dir: " << cwd << "\n";

    fs::path imgDir = fs::weakly_canonical(cwd / ".." / ".." / "images");
    std::cout << "Looking in: " << imgDir << "\n";

    auto load = [&](sf::Texture& t, const char* name) {
        fs::path p = imgDir / name;
        std::cout << "  " << name << ": " << p << "\n";
        if (!t.loadFromFile(p.string()))
            std::cerr << "Failed to load " << p << "\n";
    };

    load(t1, "tiles.png");
    load(t2, "gameover.png");
    load(t3, "enemy.png");

    sTile.setTexture(t1);
    sGame.setTexture(t2);
    sEnemy.setTexture(t3);
    sGame.setPosition(100, 100);
    sEnemy.setOrigin(20, 20);
}

void GameSession::initGrid() {
    for (int i = 0; i < M; ++i)
        for (int j = 0; j < N; ++j)
            grid[i][j] = 0;

    // fill border = 1
    for (int i = 0; i < M; ++i) {
        grid[i][0] = 1;
        grid[i][N - 1] = 1;
    }
    for (int j = 0; j < N; ++j) {
        grid[0][j] = 1;
        grid[M - 1][j] = 1;
    }
}

//
// ─── Main Loop & Reset ────
void GameSession::run() {
    // reset board & state
    initGrid();
    x = 10; y = 0; dx = dy = 0; Game = true; timer = 0.f;
    clock.restart();
    for (int i = 0; i < enemyCount; ++i)
        enemies[i] = Enemy(m_speedRange);

    // game loop
    while (m_win.isOpen()) {
        float dt = clock.restart().asSeconds();
        timer += dt;

        processEvents();
        if (Game && timer > delay) {
            updateState();
            timer = 0.f;
        }
        renderFrame();
    }
}

//
// ─── Event Handling ───
void GameSession::processEvents() {
    sf::Event e;
    while (m_win.pollEvent(e)) {
        if (e.type == sf::Event::Closed)
            m_win.close();

        if (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::Escape) {
            // reset on Esc
            for (int i = 1; i < M - 1; ++i)
                for (int j = 1; j < N - 1; ++j)
                    grid[i][j] = 0;
            x = 10; y = 0;
            Game = true;
        }
        if (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::Q) {
            // reset on Esc
            for (int i = 1; i < M - 1; ++i)
                for (int j = 1; j < N - 1; ++j)
                    grid[i][j] = 0;
            x = 10; y = 0;
            Game = false;
            m_win.close();
            return ;
        }
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) { dx = -1; dy = 0; }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) { dx = 1; dy = 0; }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) { dx = 0; dy = -1; }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) { dx = 0; dy = 1; }
}

//
// ─── Game Logic ────
void GameSession::updateState() {
    // move player with clamp
    int nx = x + dx;
    if (nx < 0) nx = 0; else if (nx > N - 1) nx = N - 1;
    int ny = y + dy;
    if (ny < 0) ny = 0; else if (ny > M - 1) ny = M - 1;
    x = nx; y = ny;

    // trail collision
    if (grid[y][x] == 2) { Game = false; return; }

    // mark trail
    if (grid[y][x] == 0) grid[y][x] = 2;

    // move enemies
    for (int i = 0; i < enemyCount; ++i)
        enemies[i].move(grid);

    // if returned to border, capture
    if (grid[y][x] == 1) {
        dx = dy = 0;

        // flood-fill from each enemy to mark reachable with -1
        for (int i = 0; i < enemyCount; ++i)
            drop(enemies[i].y / ts, enemies[i].x / ts);

        // repaint: -1 -> 0, else -> 1
        for (int i = 0; i < M; ++i) {
            for (int j = 0; j < N; ++j) {
                if (grid[i][j] == -1) {
                    grid[i][j] = 0;
                }
                else {
                    grid[i][j] = 1;
                }
            }
        }
    }

    // enemy‐trail collision
    for (int i = 0; i < enemyCount; ++i) {
        if (grid[enemies[i].y / ts][enemies[i].x / ts] == 2) {
            Game = false;
            break;
        }
    }
}

//
// ─── Drawing ────
void GameSession::renderFrame() {
    m_win.clear();

    // draw board
    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < N; ++j) {
            int c = grid[i][j];
            if (!c) continue;
            sTile.setTextureRect(
                c == 1
                ? sf::IntRect(0, 0, ts, ts)
                : sf::IntRect(54, 0, ts, ts)
            );
            sTile.setPosition(j * ts, i * ts);
            m_win.draw(sTile);
        }
    }

    // draw player
    sTile.setTextureRect(sf::IntRect(36, 0, ts, ts));
    sTile.setPosition(x * ts, y * ts);
    m_win.draw(sTile);

    // draw enemies
    sEnemy.rotate(10);
    for (int i = 0; i < enemyCount; ++i) {
        sEnemy.setPosition(enemies[i].x, enemies[i].y);
        m_win.draw(sEnemy);
    }

    // draw game over
    if (!Game) {
        m_win.draw(sGame);
        SaveLoad s; s.saveGame("Rayyan",84);
    }

    m_win.display();
}

//
// ─── Flood‐fill drop() ───
void GameSession::drop(int yy, int xx) {
    if (yy < 0 || yy >= M || xx < 0 || xx >= N) return;
    if (grid[yy][xx] != 0)         return;
    grid[yy][xx] = -1;
    drop(yy - 1, xx); drop(yy + 1, xx);
    drop(yy, xx - 1); drop(yy, xx + 1);
}
