#include "FriendsManager.h"
#include <iostream>

FriendsManager::FriendsManager() :playerCount(0) {
    for (int i = 0; i < MAXP; i++) friendsList[i] = nullptr;
}
FriendsManager::~FriendsManager() {
    for (int i = 0; i < playerCount; i++) {
        FriendNode* cur = friendsList[i];
        while (cur) { FriendNode* t = cur; cur = cur->next; delete t; }
    }
}

void FriendsManager::registerPlayer(const std::string& u) {
    if (playerCount < MAXP) players[playerCount++] = u;
}

int FriendsManager::idxOf(const std::string& u) const {
    for (int i = 0; i < playerCount; i++)
        if (players[i] == u) return i;
    return -1;
}

void FriendsManager::addFriend(int idx, const std::string& u) {
    FriendNode* n = new FriendNode(u);
    n->next = friendsList[idx];
    friendsList[idx] = n;
}

void FriendsManager::sendRequest(const std::string& from, const std::string& to) {
    int i = idxOf(from), j = idxOf(to);
    if (i < 0 || j < 0) return;
    addFriend(i, to);
    addFriend(j, from);
}

void FriendsManager::showFriends(const std::string& uname) const {
    int i = idxOf(uname);
    if (i < 0) return;
    std::cout << "Friends of " << uname << ":\n";
    for (FriendNode* n = friendsList[i]; n; n = n->next)
        std::cout << " - " << n->username << "\n";
}
