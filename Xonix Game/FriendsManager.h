#ifndef FRIENDSMANAGER_H
#define FRIENDSMANAGER_H

#include <string>

struct FriendNode {
    std::string username;
    FriendNode* next;
    FriendNode(const std::string& u) :username(u), next(nullptr) {}
};

class FriendsManager {
public:
    FriendsManager();
    ~FriendsManager();

    void registerPlayer(const std::string& uname);
    void sendRequest(const std::string& from, const std::string& to);
    void showFriends(const std::string& uname) const;

private:
    static const int MAXP = 100;
    std::string players[MAXP];
    int         playerCount;
    FriendNode* friendsList[MAXP];

    int idxOf(const std::string& u) const;
    void addFriend(int idx, const std::string& u);
};

#endif // FRIENDSMANAGER_H
