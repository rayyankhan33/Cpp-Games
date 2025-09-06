#include "SaveLoad.h"
#include <fstream>
#include <iostream>

SaveLoad::SaveLoad(const std::string& baseDir) {
    // If you want to create a data directory, you can do so here.
    // For now we ignore baseDir and write files next to the .exe.
}

bool SaveLoad::saveGame(const std::string& username, int score) {
    // Create a filename like "save_Alice.txt"
    std::string fname = "save_" + username + ".txt";
    std::ofstream out(fname);
    if (!out) {
        std::cerr << "SaveLoad: failed to open " << fname << "\n";
        return false;
    }
    // Very simple: write username then score
    out << username << "\n"
        << score << "\n";
    return true;
}
