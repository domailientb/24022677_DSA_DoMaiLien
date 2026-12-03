#include <iostream>
using namespace std;

struct AVLNode {
    int value;
    int height;
    AVLNode *left;
    AVLNode *right;
};

AVLNode *treeRoot = nullptr;

// chiều cao
int getHeight(AVLNode *node) {
    if (node == nullptr)
        return 0;

    int leftHeight = node->left ? node->left->height : 0;
    int rightHeight = node->right ? node->right->height : 0;

    return max(leftHeight, rightHeight) + 1;
}

// hệ số cân bằg
int getBalance(AVLNode *node) {
    if (node == nullptr)
        return 0;
    int leftHeight = node->left ? node->left->height : 0;
    int rightHeight = node->right ? node->right->height : 0;

    return leftHeight - rightHeight;
}

// xoay phải
AVLNode *rotateRight(AVLNode *node) {
    AVLNode *leftNode = node->left;
    AVLNode *middleNode = leftNode->right;

    leftNode->right = node;
    node->left = middleNode;

    node->height = getHeight(node);
    leftNode->height = getHeight(leftNode);

    if (treeRoot == node)
        treeRoot = leftNode;

    return leftNode;
}

// xoay trái pk
AVLNode *rotateLeftRight(AVLNode *node) {
    AVLNode *leftNode = node->left;
    AVLNode *middleNode = leftNode->right;

    leftNode->right = middleNode->left;
    node->left = middleNode->right;

    middleNode->left = leftNode;
    middleNode->right = node;

    leftNode->height = getHeight(leftNode);
    node->height = getHeight(node);
    middleNode->height = getHeight(middleNode);

    if (treeRoot == node)
        treeRoot = middleNode;

    return middleNode;
}

// xoay trái
AVLNode *rotateLeft(AVLNode *node) {
    AVLNode *rightNode = node->right;
    AVLNode *middleNode = rightNode->left;

    rightNode->left = node;
    node->right = middleNode;
    node->height = getHeight(node);
    rightNode->height = getHeight(rightNode);

    if (treeRoot == node)
        treeRoot = rightNode;

    return rightNode;
}

// xoay pk trái
AVLNode *rotateRightLeft(AVLNode *node) {
    AVLNode *rightNode = node->right;
    AVLNode *middleNode = rightNode->left;

    node->right = middleNode->left;
    rightNode->left = middleNode->right;

    middleNode->left = node;
    middleNode->right = rightNode;

    node->height = getHeight(node);
    rightNode->height = getHeight(rightNode);
    middleNode->height = getHeight(middleNode);

    if (treeRoot == node)
        treeRoot = middleNode;

    return middleNode;
}

// thêm
AVLNode *insertNode(AVLNode *node, int key) {
    if (node == nullptr) {
        return new AVLNode{key, 1, nullptr, nullptr};
    }

    if (key < node->value) {
        node->left = insertNode(node->left, key);
    }
    else if (key > node->value) {
        node->right = insertNode(node->right, key);
    }
    else {
        return node;
    }

    node->height = getHeight(node);
    int balance = getBalance(node);
    
    if (balance > 1 && getBalance(node->left) >= 0)
        return rotateRight(node);
        
    if (balance > 1 && getBalance(node->left) < 0)
        return rotateLeftRight(node);

    if (balance < -1 && getBalance(node->right) <= 0)
        return rotateLeft(node);

    if (balance < -1 && getBalance(node->right) > 0)
        return rotateRightLeft(node);

    return node;
}

// tìm nút lớn nhất ở cây con trái
AVLNode *findMax(AVLNode *node) {
    while (node != nullptr && node->right != nullptr)
        node = node->right;

    return node;
}

// tìm nút nhỏ nhất ở cây con pk
AVLNode *findMin(AVLNode *node) {
    while (node != nullptr && node->left != nullptr)
        node = node->left;

    return node;
}

// xóa
AVLNode *removeNode(AVLNode *node, int key) {
    if (node == nullptr)
        return nullptr;

    if (key < node->value) {
        node->left = removeNode(node->left, key);
    }
    else if (key > node->value) {
        node->right = removeNode(node->right, key);
    }
    else {
        if (node->left == nullptr && node->right == nullptr) {
            if (node == treeRoot)
                treeRoot = nullptr;

            delete node;
            return nullptr;
        }
        if (getHeight(node->left) > getHeight(node->right)) {
            AVLNode *temp = findMax(node->left);
            node->value = temp->value;
            node->left = removeNode(node->left, temp->value);
        }
        else {
            AVLNode *temp = findMin(node->right);
            node->value = temp->value;
            node->right = removeNode(node->right, temp->value);
        }
    }

    node->height = getHeight(node);
    int balance = getBalance(node);

    if (balance > 1 && getBalance(node->left) >= 0)
        return rotateRight(node);

    if (balance > 1 && getBalance(node->left) < 0)
        return rotateLeftRight(node);

    if (balance < -1 && getBalance(node->right) <= 0)
        return rotateLeft(node);

    if (balance < -1 && getBalance(node->right) > 0)
        return rotateRightLeft(node);

    return node;
}

// duyệt
void inorder(AVLNode *node) {
    if (node == nullptr)
        return;

    inorder(node->left);
    cout << node->value << " ";
    inorder(node->right);
}

// tìm kiếm
AVLNode *searchNode(AVLNode *node, int key) {
    if (node == nullptr || node->value == key)
        return node;

    if (key < node->value)
        return searchNode(node->left, key);

    return searchNode(node->right, key);
}

