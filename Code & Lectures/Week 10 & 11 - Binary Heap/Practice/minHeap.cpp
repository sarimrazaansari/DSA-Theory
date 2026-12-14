
#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node *left, *right, *parent;

    Node(int d) {
        data = d;
        left = right = parent = nullptr;
    }
};

class MinHeap {
    Node* root;
    Node* nodes[100];
    int size;

public:
    MinHeap() {
        root = nullptr;
        size = 0;
    }

    void insert(int value) {
        Node* newNode = new Node(value);
        nodes[size] = newNode;

        if (size == 0) {
            root = newNode;
        }
        else {
            int parentIndex = (size - 1) / 2;
            Node* p = nodes[parentIndex];

            newNode->parent = p;

            if (p->left == nullptr)
                p->left = newNode;
            else
                p->right = newNode;
        }

        size++;

        // Heapify Up
        Node* current = newNode;

        while (current->parent != nullptr &&
               current->data < current->parent->data) {

            swap(current->data,current->parent->data);

            current = current->parent;
        }
    }

    void deleteMin() {
        if (size == 0) {
            cout << "Heap is empty\n";
            return;
        }

        cout << "Deleted: " << root->data << endl;

        root->data = nodes[size - 1]->data;

        Node* last = nodes[size - 1];

        if (last->parent == nullptr)
            root = nullptr;
        else if (last->parent->left == last)
            last->parent->left = nullptr;
        else
            last->parent->right = nullptr;

        delete last;
        size--;

        // Heapify Down
        Node* current = root;

        while (current != nullptr) {
            Node* smallest = current;

            if (current->left != nullptr &&
                current->left->data < smallest->data)
                smallest = current->left;

            if (current->right != nullptr &&
                current->right->data < smallest->data)
                smallest = current->right;

            if (smallest == current)
                break;

            swap(current->data,smallest->data);

            current = smallest;
        }
    }

    void display() {
        cout << "Heap: ";
        for (int i = 0; i < size; i++)
            cout << nodes[i]->data << " ";
        cout << endl;
    }
};

int main() {
    MinHeap h;

    h.insert(40);
    h.insert(20);
    h.insert(30);
    h.insert(10);
    h.insert(50);

    h.display();

    h.deleteMin();
    h.display();

    return 0;
}
