#include "Inventory.h"

// Helper: height or 0 if null
static int nodeHeight(ThemeNode* n) {
    return n ? n->height : 0;
}

Inventory::Inventory()
    : root(nullptr)
{}

void Inventory::insert(int id,
    const std::string& name,
    const std::string& desc)
{
    root = insertNode(root, id, name, desc);
}

ThemeNode* Inventory::getRoot() const {
    return root;
}

ThemeNode* Inventory::insertNode(ThemeNode* node,
    int id,
    const std::string& name,
    const std::string& desc)
{
    if (!node)
        return new ThemeNode(id, name, desc);

    if (id < node->id)
        node->left = insertNode(node->left, id, name, desc);
    else if (id > node->id)
        node->right = insertNode(node->right, id, name, desc);
    else
        return node;  

    updateHeight(node);
    int balance = getBalance(node);

    // Left Left
    if (balance > 1 && id < node->left->id)
        return rotateRight(node);
    // Right Right
    if (balance < -1 && id > node->right->id)
        return rotateLeft(node);
    // Left Right
    if (balance > 1 && id > node->left->id) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    // Right Left
    if (balance < -1 && id < node->right->id) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

int Inventory::getHeight(ThemeNode* node) {
    return node ? node->height : 0;
}

void Inventory::updateHeight(ThemeNode* node) {
    int lh = nodeHeight(node->left);
    int rh = nodeHeight(node->right);
    node->height = (lh > rh ? lh : rh) + 1;
}

int Inventory::getBalance(ThemeNode* node) {
    return node ? nodeHeight(node->left) - nodeHeight(node->right) : 0;
}

ThemeNode* Inventory::rotateRight(ThemeNode* y) {
    ThemeNode* x = y->left;
    ThemeNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    updateHeight(y);
    updateHeight(x);
    return x;
}

ThemeNode* Inventory::rotateLeft(ThemeNode* x) {
    ThemeNode* y = x->right;
    ThemeNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    return y;
}
