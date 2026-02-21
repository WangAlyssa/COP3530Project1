#include "AVLTree.h"
#include <algorithm> 

// AVL Tree implementation
int AVLTree::getHeight(Node* node) {
    return node ? node->height : 0;
}

int AVLTree::getBalance(Node* node) {
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

void AVLTree::updateHeight(Node* node) {
    if (node) {
        node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
    }
}

// Rotation functions
Node* AVLTree::rotateRight(Node* node) {
    Node* newRoot = node->left;
    Node* transferNode = newRoot->right;

    newRoot->right = node;
    node->left = transferNode;

    updateHeight(node);
    updateHeight(newRoot);

    return newRoot;
}

Node* AVLTree::rotateLeft(Node* node) {
    Node* newRoot = node->right;
    Node* transferNode = newRoot->left;

    newRoot->left = node;
    node->right = transferNode;

    updateHeight(node);
    updateHeight(newRoot);

    return newRoot;
}

// Double rotations
Node* AVLTree::rotateLeftRight(Node* node) {
    node->left = rotateLeft(node->left);
    return rotateRight(node);
}

Node* AVLTree::rotateRightLeft(Node* node) {
    node->right = rotateRight(node->right);
    return rotateLeft(node);
}

// Insert and Remove helpers
Node* AVLTree::insertHelper(Node* node, std::string name, std::string id, bool& success) {
    if (!node) {
        return new Node(name, id);
    }

    if (id < node->gatorID) {
        node->left = insertHelper(node->left, name, id, success);
    } else if (id > node->gatorID) {
        node->right = insertHelper(node->right, name, id, success);
    } else {
        success = false;
        return node;
    }

    updateHeight(node);

    int balance = getBalance(node);

    if (balance > 1) {
        if (id < node->left->gatorID) {
            return rotateRight(node);
        } else {
            return rotateLeftRight(node);
        }
    }

    if (balance < -1) {
        if (id > node->right->gatorID) {
            return rotateLeft(node);
        } else {
            return rotateRightLeft(node);
        }
    }

    return node;
}

// Helper to find the inorder successor (smallest node in the right subtree)
Node* AVLTree::getInorderSuccessor(Node* node) {
    Node* current = node;
    while (current && current->left != nullptr) {
        current = current->left;
    }
    return current;
}

// Remove helper function
Node* AVLTree::removeHelper(Node* node, std::string id, bool& success) {
    if (!node) {
        success = false;
        return node;
    }

    if (id < node->gatorID) {
        node->left = removeHelper(node->left, id, success);
    } else if (id > node->gatorID) {
        node->right = removeHelper(node->right, id, success);
    } else {
        if (!node->left || !node->right) {
            Node* temp = node->left ? node->left : node->right;
            if (!temp) {
                temp = node;
                node = nullptr;
            } else {
                *node = *temp; 
            }
            delete temp;
        } else {
            Node* temp = getInorderSuccessor(node->right);
            node->gatorID = temp->gatorID;
            node->name = temp->name;
            node->right = removeHelper(node->right, temp->gatorID, success);
        }
    }

    if (!node) return node;
    
    // Update height and balance the node
    updateHeight(node);
    int balance = getBalance(node);

    if (balance > 1) {
        if (getBalance(node->left) >= 0) {
            return rotateRight(node);
        } else {
            return rotateLeftRight(node);
        }
    }
    if (balance < -1) {
        if (getBalance(node->right) <= 0) {
            return rotateLeft(node);
        } else {
            return rotateRightLeft(node);
        }
    }

    return node;
}

// Search helpers
void AVLTree::searchIDHelper(Node* node, std::string id, bool& found) {
    if (!node) return;
    if (node->gatorID == id) {
        std::cout << node->name << "\n";
        found = true;
        return;
    }
    if (id < node->gatorID) {
        searchIDHelper(node->left, id, found);
    } else {
        searchIDHelper(node->right, id, found);
    }
}

// For name search, we need to traverse the entire tree since names are not unique
void AVLTree::searchNameHelper(Node* node, std::string name, bool& found) {
    if (!node) return;
    if (node->name == name) {
        std::cout << node->gatorID << "\n";
        found = true;
    }
    searchNameHelper(node->left, name, found);
    searchNameHelper(node->right, name, found);
}

// Traversal helpers
void AVLTree::getInorder(Node* node, std::vector<Node*>& nodes) {
    if (!node) return;
    getInorder(node->left, nodes);
    nodes.push_back(node);
    getInorder(node->right, nodes);
}

// Preorder: Node -> Left -> Right
void AVLTree::getPreorder(Node* node, std::vector<Node*>& nodes) {
    if (!node) return;
    nodes.push_back(node);
    getPreorder(node->left, nodes);
    getPreorder(node->right, nodes);
}

// Postorder: Left -> Right -> Node
void AVLTree::getPostorder(Node* node, std::vector<Node*>& nodes) {
    if (!node) return;
    getPostorder(node->left, nodes);
    getPostorder(node->right, nodes);
    nodes.push_back(node);
}

// Destructor
void AVLTree::destroyTree(Node* node) {
    if (node) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

// Public interface
void AVLTree::insert(std::string name, std::string id) {
    bool success = true;
    root = insertHelper(root, name, id, success);
    if (success) std::cout << "successful\n";
    else std::cout << "unsuccessful\n";
}

void AVLTree::remove(std::string id) {
    bool success = true;
    root = removeHelper(root, id, success);
    if (success) std::cout << "successful\n";
    else std::cout << "unsuccessful\n";
}

void AVLTree::searchID(std::string id) {
    bool found = false;
    searchIDHelper(root, id, found);
    if (!found) std::cout << "unsuccessful\n";
}

void AVLTree::searchName(std::string name) {
    bool found = false;
    searchNameHelper(root, name, found);
    if (!found) std::cout << "unsuccessful\n";
}

void AVLTree::printInorder() {
    std::vector<Node*> nodes;
    getInorder(root, nodes);
    for (size_t i = 0; i < nodes.size(); ++i) {
        std::cout << nodes[i]->name << (i == nodes.size() - 1 ? "" : ", ");
    }
    std::cout << "\n";
}

void AVLTree::printPreorder() {
    std::vector<Node*> nodes;
    getPreorder(root, nodes);
    for (size_t i = 0; i < nodes.size(); ++i) {
        std::cout << nodes[i]->name << (i == nodes.size() - 1 ? "" : ", ");
    }
    std::cout << "\n";
}

void AVLTree::printPostorder() {
    std::vector<Node*> nodes;
    getPostorder(root, nodes);
    for (size_t i = 0; i < nodes.size(); ++i) {
        std::cout << nodes[i]->name << (i == nodes.size() - 1 ? "" : ", ");
    }
    std::cout << "\n";
}

void AVLTree::printLevelCount() {
    std::cout << getHeight(root) << "\n";
}

void AVLTree::removeInorder(int n) {
    std::vector<Node*> nodes;
    getInorder(root, nodes);
    if (n >= 0 && n < static_cast<int>(nodes.size())) {
        std::string targetID = nodes[n]->gatorID;
        remove(targetID);
    } else {
        std::cout << "unsuccessful\n";
    }
}