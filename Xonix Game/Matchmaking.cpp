#include "Matchmaking.h"

Matchmaking::Matchmaking() :count(0) {
    for (int i = 0; i < MAXQ; i++) queue[i] = nullptr;
}

void Matchmaking::enqueue(Player* p) {
    if (count < MAXQ) {
        queue[count++] = p;
        // bubble-sort highest first
        for (int i = 0; i < count; i++)
            for (int j = 0; j < count - 1; j++)
                if (queue[j]->getTotalPoints() < queue[j + 1]->getTotalPoints())
                    std::swap(queue[j], queue[j + 1]);
    }
}

Player* Matchmaking::dequeue() {
    if (count == 0) return nullptr;
    Player* p = queue[0];
    for (int i = 1; i < count; i++) queue[i - 1] = queue[i];
    --count;
    return p;
}

int Matchmaking::size() const {
    return count;
}
