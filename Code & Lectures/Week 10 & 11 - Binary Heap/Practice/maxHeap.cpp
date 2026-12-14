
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

class MaxHeap {
    Node* root;
    Node* nodes[100];   //Stores pointers to all nodes in level-order.
    int size;           //Number of nodes currently present.

public:
    MaxHeap() {
        root = nullptr;
        size = 0;
    }
    
    // a new of insertation of binary tree ie level order last time we use BFS
    void insert(int value) {
        Node* newNode = new Node(value);
        nodes[size] = newNode;      //level order traversal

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
               current->data > current->parent->data) {

            swap(current->data,current->parent->data);

            current = current->parent;  //current go up
        }
    }

    void deleteMax() {
        if (size == 0) {
            cout << "Heap is empty\n";
            return;
        }

        cout << "Deleted: " << root->data << endl;

        root->data = nodes[size - 1]->data;     //Replace root with the last node's value

        Node* last = nodes[size - 1];       //very last node
    
        if (last->parent == nullptr)    //if only root
            root = nullptr;
        else if (last->parent->left == last)    //setting last to nullptr
            last->parent->left = nullptr;
        else
            last->parent->right = nullptr;

        delete last;
        size--;

        // Heapify Down
        Node* current = root;

        while (current != nullptr) {
            Node* largest = current;

            //finding largest from left and right then perform swap
            if (current->left != nullptr &&
                current->left->data > largest->data)
                largest = current->left;

            if (current->right != nullptr &&
                current->right->data > largest->data)
                largest = current->right;

            if (largest == current)
                break;

            swap(current->data,largest->data);

            current = largest;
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
    MaxHeap h;

    h.insert(40);
    h.insert(20);
    h.insert(30);
    h.insert(10);
    h.insert(50);

    h.display();

    h.deleteMax();
    h.display();

    return 0;
}
