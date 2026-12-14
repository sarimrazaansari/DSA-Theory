#include <iostream>
using namespace std;

struct Node
{
    int key;
    int height;
    Node* left;
    Node* right;
};

int heightOf(Node* n)
{
    return n == nullptr ? 0 : n->height;
}

int maxOf(int a, int b)
{
    return a > b ? a : b;
}

void updateHeight(Node* n)
{
    n->height = 1 + maxOf(heightOf(n->left), heightOf(n->right));
}

int balanceOf(Node* n)
{
    return n == nullptr ? 0 : heightOf(n->left) - heightOf(n->right);
}

Node* rotateRight(Node* y)
{
    Node* x = y->left;
    Node* t = x->right;
    x->right = y;
    y->left = t;
    updateHeight(y);
    updateHeight(x);
    return x;
}

Node* rotateLeft(Node* x)
{
    Node* y = x->right;
    Node* t = y->left;
    y->left = x;
    x->right = t;
    updateHeight(x);
    updateHeight(y);
    return y;
}

Node* rebalance(Node* n)
{
    updateHeight(n);
    int bf = balanceOf(n);
    if (bf > 1)
    {
        if (balanceOf(n->left) >= 0)
        {
            cout << "  LL rotation at " << n->key << "\n";
            return rotateRight(n);
        }
        cout << "  LR rotation at " << n->key << "\n";
        n->left = rotateLeft(n->left);
        return rotateRight(n);
    }
    if (bf < -1)
    {
        if (balanceOf(n->right) <= 0)
        {
            cout << "  RR rotation at " << n->key << "\n";
            return rotateLeft(n);
        }
        cout << "  RL rotation at " << n->key << "\n";
        n->right = rotateRight(n->right);
        return rotateLeft(n);
    }
    return n;
}

Node* newNode(int key)
{
    Node* n = new Node;
    n->key = key;
    n->height = 1;
    n->left = nullptr;
    n->right = nullptr;
    return n;
}

Node* insertNode(Node* r, int key)
{
    if (r == nullptr) return newNode(key);
    if (key < r->key) r->left = insertNode(r->left, key);
    else if (key > r->key) r->right = insertNode(r->right, key);
    else return r;
    return rebalance(r);
}

Node* minNode(Node* r)
{
    while (r->left != nullptr) r = r->left;
    return r;
}

Node* removeNode(Node* r, int key)
{
    if (r == nullptr) return r;
    if (key < r->key) r->left = removeNode(r->left, key);
    else if (key > r->key) r->right = removeNode(r->right, key);
    else
    {
        if (r->left == nullptr || r->right == nullptr)
        {
            Node* t = r->left != nullptr ? r->left : r->right;
            delete r;
            return t;
        }
        Node* s = minNode(r->right);
        r->key = s->key;
        r->right = removeNode(r->right, s->key);
    }
    return rebalance(r);
}

void inorder(Node* n)
{
    if (n == nullptr) return;
    inorder(n->left);
    cout << n->key << " ";
    inorder(n->right);
}

void preorder(Node* n)
{
    if (n == nullptr) return;
    cout << n->key << " ";
    preorder(n->left);
    preorder(n->right);
}

void postorder(Node* n)
{
    if (n == nullptr) return;
    postorder(n->left);
    postorder(n->right);
    cout << n->key << " ";
}

void levelorder(Node* root)
{
    if (root == nullptr) return;
    Node* q[100];
    int front = 0;
    int rear = 0;
    q[rear++] = root;
    while (front < rear)
    {
        Node* n = q[front++];
        cout << n->key << " ";
        if (n->left != nullptr) q[rear++] = n->left;
        if (n->right != nullptr) q[rear++] = n->right;
    }
}

bool checkAVL(Node* n)
{
    if (n == nullptr) return true;
    int bf = balanceOf(n);
    if (bf > 1 || bf < -1) return false;
    return checkAVL(n->left) && checkAVL(n->right);
}

void destroy(Node* n)
{
    if (n == nullptr) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

int main()
{
    int ins[19] = {45, 25, 65, 15, 35, 55, 75, 10, 20, 30, 40, 50, 60, 80, 5, 8, 7, 27, 26};
    int del[6] = {80, 75, 65, 55, 45, 35};
    Node* root = nullptr;

    for (int i = 0; i < 19; i++)
    {
        cout << "Insert " << ins[i] << "\n";
        root = insertNode(root, ins[i]);
    }

    cout << "Insert 6\n";
    root = insertNode(root, 6);

    for (int i = 0; i < 6; i++)
    {
        cout << "Delete " << del[i] << "\n";
        root = removeNode(root, del[i]);
    }

    cout << "\nInorder: ";
    inorder(root);
    cout << "\nPostorder: ";
    postorder(root);
    cout << "\nPreorder: ";
    preorder(root);
    cout << "\nLevelorder: ";
    levelorder(root);
    cout << "\nAVL property satisfied: " << (checkAVL(root) ? "Yes" : "No") << "\n";

    destroy(root);
    return 0;
}