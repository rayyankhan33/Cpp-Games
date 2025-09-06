#ifndef LEADERBOARD_H
#define LEADERBOARD_H

class Leaderboard {
public:
    Leaderboard();
    void update(long long pid, int pts);
    void display() const;

private:
    static const int MAX = 10;
    struct Entry { long long id; int score; };
    Entry heap[MAX];
    int   size;

    void heapifyUp(int i);
    void heapifyDown(int i);
};

#endif // LEADERBOARD_H
