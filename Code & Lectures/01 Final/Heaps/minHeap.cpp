#include <iostream>
using namespace std;

class Node{
    public:
        int data;
        Node* left, *right, *parent;

        Node(int d):data(d){
            left=right=parent=nullptr;
        }
};

class minHeap{
    Node* root;
    Node* nodes[100];   //level order
    int size;

public:

    minHeap(){
        root=nullptr;
        size=0;
    }

    void insert(int value){
        Node* newNode= new Node(value);
        nodes[size]=newNode;
        if(size==0){
            root=newNode;
        }
        else{
            int parentIndex=(size-1)/2;
            Node* p=nodes[parentIndex];

            newNode->parent=p;

            if(p->left==nullptr) p->left=newNode;
            else p->right=newNode;
        }

        //heapify up
        Node* temp=newNode;

        while (temp->parent!=nullptr && temp->data < temp->parent->data){
            swap(temp->data,temp->parent->data);

            temp=temp->parent;
        }
        size++;
    }

    void deleteMin(){
        if(size==0) return;

        cout<<"Deleted"<<root->data<<endl;

        root->data=nodes[size-1]->data;

        Node* last= nodes[size-1];

        if(last->parent==nullptr) root=nullptr;
        else if(last->parent->left==last) last->parent->left=nullptr;
        else last->parent->right=nullptr;

        delete last;
        size--;

        //heapify down
        Node* temp=root;

        while(temp!=nullptr){
            Node* smallest=temp;

            if(temp->left!=nullptr && smallest->data > temp->left->data) smallest=temp->left;
            if(temp->right!=nullptr && smallest->data > temp->right->data) smallest=temp->right;
            if(smallest==temp) break;

            swap(smallest->data,temp->data);

            temp=smallest;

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
    minHeap h;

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