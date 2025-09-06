#ifndef PLAYER_H
#define PLAYER_H

#include <string>

class Player {
    std::string username;
    int highScore;
    int currentScore;
    int wins;
    int losses;

public:
    // Only one ctor now: just the username
    Player(const std::string& name);

    // Identity
    const std::string& getUsername()   const { return username; }
    const std::string& getPlayerID()   const { return username; }

    // Scores & stats
    int getHighScore()     const { return highScore; }
    int getCurrentScore()  const { return currentScore; }
    int getTotalPoints()   const { return currentScore; }
    int getWins()          const { return wins; }
    int getLosses()        const { return losses; }

    // Mutators
    void setCurrentScore(int s) { currentScore = s; }

    // Load this player’s high score from the single highscores.txt
    void loadHighScore();
};

#endif // PLAYER_H
