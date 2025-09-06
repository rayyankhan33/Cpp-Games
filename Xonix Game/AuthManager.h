#ifndef AUTHMANAGER_H
#define AUTHMANAGER_H

#include <string>

class AuthManager {
public:
    AuthManager(const std::string& credentialsFile);

    bool registerUser(const char* username,
        const char* password,
        const char* nickname = "",
        const char* email = "");

    bool loginUser(const char* username,
        const char* password);

private:
    const std::string m_file;

    bool isUsernameTaken(const char* username);
    bool isPasswordStrong(const char* pwd);
    long long hashPassword(const char* s);
};

#endif // AUTHMANAGER_H
