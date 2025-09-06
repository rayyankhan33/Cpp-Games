// Utils.h

#ifndef UTILS_H
#define UTILS_H

#include <cstdlib>
#include <ctime>
#include <cstdint>
#include <string>

namespace Utils {
    // Seeds the C‐style RNG with time(0):
    inline void initRandom() {
        std::srand(static_cast<unsigned>(std::time(nullptr)));
    }

    // Extra seed function (your AuthManager.cpp was calling Utils::seed):
    inline void seed(unsigned s) {
        std::srand(s);
    }

    // A simple hash of a string (your AuthManager.cpp was calling Utils::hashString):
    // Here we use a basic multiplicative hash (31‐based).
    inline uint64_t hashString(const std::string& str) {
        uint64_t h = 146527ULL;
        for (unsigned char c : str) {
            h = h * 31 + c;
        }
        return h;
    }
}

#endif // UTILS_H
