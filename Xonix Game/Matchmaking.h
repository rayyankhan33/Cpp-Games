#ifndef MATCHMAKING_H
#define MATCHMAKING_H

#include "Player.h"

class Matchmaking {
public:
    Matchmaking();
    void enqueue(Player* p);
    Player* dequeue();
    int  size() const;

private:
    static const int MAXQ = 100;
    Player* queue[MAXQ];
    int     count;
};

#endif // MATCHMAKING_H
