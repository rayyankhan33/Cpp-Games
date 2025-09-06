#include "Player.h"
#include <fstream>

Player::Player(const std::string& name)
    : username(name)
    , highScore(0)
    , currentScore(0)
    , wins(0)
    , losses(0)
{
    loadHighScore();
}

void Player::loadHighScore() {
    std::ifstream in("highscores.txt");
    if (!in) {
        highScore = 0;
        return;
    }
    std::string u;
    int s;
    while (in >> u >> s) {
        if (u == username) {
            highScore = s;
            return;
        }
    }
    highScore = 0;
}
