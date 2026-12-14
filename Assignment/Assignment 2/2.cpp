#include <iostream>
using namespace std;

class Node {
public:
    int key;
    Node* left;
    Node* right;

    Node(int value) {
        key = value;
        left = nullptr;
        right = nullptr;
    }
};

class BST {
private:
    Node* root;

    Node* insert(Node* node, int key) {
        if (node == nullptr)
            return new Node(key);

        if (key < node->key)
            node->left = insert(node->left, key);

        else if (key > node->key)
            node->right = insert(node->right, key);

        return node;
    }

    bool search(Node* node, int key) {
        if (node == nullptr)
            return false;

        if (node->key == key)
            return true;

        if (key < node->key)
            return search(node->left, key);

        return search(node->right, key);
    }

    Node* findMin(Node* node) {
        if (node == nullptr)
            return nullptr;

        while (node->left != nullptr)
            node = node->left;

        return node;
    }

    Node* findMax(Node* node) {
        if (node == nullptr)
            return nullptr;

        while (node->right != nullptr)
            node = node->right;

        return node;
    }

    Node* deleteNode(Node* node, int key) {
        if (node == nullptr)
            return nullptr;

        if (key < node->key) {
            node->left = deleteNode(node->left, key);
        }
        else if (key > node->key) {
            node->right = deleteNode(node->right, key);
        }
        else {
            if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                return temp;
            }

            if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            Node* successor = findMin(node->right);

            node->key = successor->key;

            node->right = deleteNode(
                node->right, successor->key
            );
        }

        return node;
    }

    int height(Node* node) {
        if (node == nullptr)
            return -1;

        int leftHeight = height(node->left);
        int rightHeight = height(node->right);

        if (leftHeight > rightHeight)
            return leftHeight + 1;

        return rightHeight + 1;
    }

    Node* successor(Node* node, int key) {
        Node* current = node;
        Node* candidate = nullptr;

        while (current != nullptr) {
            if (key < current->key) {
                candidate = current;
                current = current->left;
            }
            else if (key > current->key) {
                current = current->right;
            }
            else {
                if (current->right != nullptr)
                    return findMin(current->right);

                return candidate;
            }
        }

        return nullptr;
    }

    void inorder(Node* node) {
        if (node == nullptr)
            return;

        inorder(node->left);
        cout << node->key << " ";
        inorder(node->right);
    }

public:
    BST() {
        root = nullptr;
    }

    void insert(int key) {
        root = insert(root, key);
    }

    bool search(int key) {
        return search(root, key);
    }

    void deleteKey(int key) {
        root = deleteNode(root, key);
    }

    int findMin() {
        Node* temp = findMin(root);

        if (temp == nullptr)
            return -1;

        return temp->key;
    }

    int findMax() {
        Node* temp = findMax(root);

        if (temp == nullptr)
            return -1;

        return temp->key;
    }

    int height() {
        return height(root);
    }

    int inorderSuccessor(int key) {
        Node* temp = successor(root, key);

        if (temp == nullptr)
            return -1;

        return temp->key;
    }

    void display() {
        inorder(root);
        cout << endl;
    }
};

int main() {
    BST tree;

    tree.insert(10);
    tree.insert(20);
    tree.insert(30);
    tree.insert(40);
    tree.insert(50);
    tree.insert(25);

    cout << "Inorder: ";
    tree.display();

    cout << "Search 30: "
         << tree.search(30) << endl;

    cout << "Minimum: "
         << tree.findMin() << endl;

    cout << "Maximum: "
         << tree.findMax() << endl;

    cout << "Height: "
         << tree.height() << endl;

    cout << "Successor of 20: "
         << tree.inorderSuccessor(20) << endl;

    tree.deleteKey(30);

    cout << "After deleting 30: ";
    tree.display();

    return 0;
}