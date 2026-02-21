#pragma once
#include <iostream>
#include <string>
#include <vector>

// Node structure for AVL Tree
struct Node {
    std::string name;
    std::string gatorID;
    int height;
    Node* left;
    Node* right;

    Node(std::string n, std::string id) : name(n), gatorID(id), height(1), left(nullptr), right(nullptr) {}
};

class AVLTree {
private:
    Node* root;
    int getHeight(Node* node);
    int getBalance(Node* node);
    void updateHeight(Node* node);

    // Rotation helpers
    Node* rotateLeft(Node* node);
    Node* rotateRight(Node* node);
    Node* rotateLeftRight(Node* node);
    Node* rotateRightLeft(Node* node);
    Node* insertHelper(Node* node, std::string name, std::string id, bool& success);
    Node* removeHelper(Node* node, std::string id, bool& success);
    Node* getInorderSuccessor(Node* node);
    Node* removeInorderHelper(Node* node, int& n, bool& success);
    
    // Search helpers
    void searchIDHelper(Node* node, std::string id, bool& found);
    void searchNameHelper(Node* node, std::string name, bool& found);
    void getInorder(Node* node, std::vector<Node*>& nodes);
    void getPreorder(Node* node, std::vector<Node*>& nodes);
    void getPostorder(Node* node, std::vector<Node*>& nodes);
    void destroyTree(Node* node);

public:
    AVLTree() : root(nullptr) {}
    ~AVLTree() { destroyTree(root); }
    // Public interface
    void insert(std::string name, std::string id);
    void remove(std::string id);
    void searchID(std::string id);
    void searchName(std::string name);
    
    void printInorder();
    void printPreorder();
    void printPostorder();
    void printLevelCount();
    void removeInorder(int n);
};