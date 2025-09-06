#include "Leaderboard.h"
#include <iostream>

Leaderboard::Leaderboard() :size(0) {}

void Leaderboard::heapifyUp(int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (heap[i].score > heap[p].score) {
            std::swap(heap[i], heap[p]);
            i = p;
        }
        else break;
    }
}


void Leaderboard::heapifyDown(int i) {
    while (true) {
        int l = 2 * i + 1, r = 2 * i + 2, s = i;
        if (l < size && heap[l].score < heap[s].score) s = l;
        if (r < size && heap[r].score < heap[s].score) s = r;
        if (s != i) { std::swap(heap[i], heap[s]); i = s; }
        else break;
    }
}

void Leaderboard::update(long long pid, int pts) {
    for (int i = 0; i < size; i++) {
        if (heap[i].id == pid) {
            heap[i].score = pts;
            heapifyDown(i);
            return;
        }
    }
    if (size < MAX) {
        heap[size] = { pid,pts };
        heapifyUp(size++);
    }
    else if (pts > heap[0].score) {
        heap[0] = { pid,pts };
        heapifyDown(0);
    }
}

void Leaderboard::display() const {
    Entry tmp[MAX];
    int ts = size;
    for (int i = 0; i < ts; i++) tmp[i] = heap[i];
    for (int i = 0; i < ts; i++) {
        int mx = i;
        for (int j = i + 1; j < ts; j++)
            if (tmp[j].score > tmp[mx].score) mx = j;
        std::swap(tmp[i], tmp[mx]);
    }
    std::cout << "=== Leaderboard ===\n";
    for (int i = 0; i < ts; i++)
        std::cout << i + 1 << ". ID:" << tmp[i].id << " Pts:" << tmp[i].score << "\n";
}
