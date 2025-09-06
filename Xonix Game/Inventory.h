#ifndef INVENTORY_H
#define INVENTORY_H

#include <string>

struct ThemeNode {
    int           id;
    std::string   name;
    std::string   description;
    ThemeNode* left;
    ThemeNode* right;
    int           height;
    ThemeNode(int i, const std::string& n, const std::string& d)
        : id(i), name(n), description(d),
        left(nullptr), right(nullptr), height(1)
    {}
};

class Inventory {
public:
    Inventory();
    // Insert a theme with unique ID
    void insert(int id, const std::string& name, const std::string& desc);
    // Access root for traversal
    ThemeNode* getRoot() const;

private:
    ThemeNode* root;

    ThemeNode* insertNode(ThemeNode* node,
        int id,
        const std::string& name,
        const std::string& desc);
    int getHeight(ThemeNode* node);
    int getBalance(ThemeNode* node);
    void updateHeight(ThemeNode* node);
    ThemeNode* rotateRight(ThemeNode* y);
    ThemeNode* rotateLeft(ThemeNode* x);
};

#endif // INVENTORY_H
