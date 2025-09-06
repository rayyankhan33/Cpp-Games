#ifndef SCOREMANAGER_H
#define SCOREMANAGER_H

#include "Player.h"

// Awards points and, on game‐over, updates the global highscores.txt
class ScoreManager {
    Player& player;
    int bonusCount = 0;

public:
    ScoreManager(Player& p);

    // Call after each capture move
    void addCaptured(int cap);

    // At game‐over, update highscores.txt if needed
    void updateHighScore();
};

#endif // SCOREMANAGER_H
