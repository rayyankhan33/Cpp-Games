#include "ScoreManager.h"
#include <fstream>
#include <map>
#include <iostream>

ScoreManager::ScoreManager(Player& p)
    : player(p)
{
    player.setCurrentScore(0);
}

void ScoreManager::addCaptured(int cap) {
    int threshold = bonusCount < 3 ? 10 : 5;
    int multiplier = (cap > threshold)
        ? (bonusCount >= 5 ? 4 : 2)
        : 1;
    if (cap > threshold) ++bonusCount;

    int newScore = player.getCurrentScore() + cap * multiplier;
    player.setCurrentScore(newScore);
}

void ScoreManager::updateHighScore() {
    int curr = player.getCurrentScore();
    // first, load the entire file into a map
    std::map<std::string, int> table;
    {
        std::ifstream in("highscores.txt");
        std::string u; int s;
        while (in >> u >> s) {
            table[u] = s;
        }
    }
    // check & update this player
    auto it = table.find(player.getUsername());
    if (it == table.end() || curr > it->second) {
        table[player.getUsername()] = curr;
        // write back the entire table
        std::ofstream out("highscores.txt", std::ios::trunc);
        if (!out) {
            std::cerr << "Error writing highscores.txt\n";
            return;
        }
        for (auto& e : table) {
            out << e.first << " " << e.second << "\n";
        }
    }
}
