#include "AuthManager.h"
#include "Utils.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <ctime>
#include <cctype>

AuthManager::AuthManager(const std::string& credentialsFile)
    : m_file(credentialsFile)
{
}

bool AuthManager::isUsernameTaken(const char* u) {
    std::ifstream in(m_file);
    if (!in) return false;
    std::string line;
    while (std::getline(in, line)) {
        auto sep = line.find('|');
        if (sep != std::string::npos && line.substr(0, sep) == u)
            return true;
    }
    return false;
}

bool AuthManager::isPasswordStrong(const char* p) {
    bool hasUpper = false, hasLower = false, hasDigit = false;
    for (const char* c = p; *c; ++c) {
        if (std::isupper(*c)) hasUpper = true;
        if (std::islower(*c)) hasLower = true;
        if (std::isdigit(*c)) hasDigit = true;
    }
    return hasUpper && hasLower && hasDigit && std::strlen(p) >= 6;
}

bool AuthManager::loginUser(const char* u, const char* p) {
    std::ifstream in(m_file);
    if (!in) return false;
    std::string line;
    while (std::getline(in, line)) {
        std::istringstream iss(line);
        std::string name, hash;
        if (std::getline(iss, name, '|') &&
            std::getline(iss, hash, '|'))
        {
            uint64_t hval = Utils::hashString(p);
            if (name == u && std::to_string(hval) == hash)
                return true;
        }
    }
    return false;
}

bool AuthManager::registerUser(const char* u, const char* p,
    const char* nick, const char* email)
{
    if (isUsernameTaken(u) || !isPasswordStrong(p))
        return false;

    std::ofstream out(m_file, std::ios::app);
    if (!out) return false;

    uint64_t hval = Utils::hashString(p);
    out << u << "|" << hval << "|"
        << static_cast<uint64_t>(std::time(nullptr))
        << "|" << nick << "|" << email
        << "\n";
    return true;
}
