#ifndef SAVELOAD_H
#define SAVELOAD_H

#include <string>

class SaveLoad {
public:
    SaveLoad(const std::string& baseDir = "");


    bool saveGame(const std::string& username, int score);

};

#endif // SAVELOAD_H
