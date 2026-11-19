#include <iostream>
using namespace std;

class Node{
    public:
        int key;
        Node* left;
        Node* right;
        int height;

        Node(int k):key(k){
            left=right=nullptr;
            height=1;
        }
};

class AVL{
    Node* root;

    int getHeight(Node *node){
        if(node==nullptr) return 0;
        return node->height;
    }

    int getBF(Node* node){
        if(node==nullptr) return 0;
        return getHeight(node->left)-getHeight(node->right);
    }

    Node* rightRotate(Node* y){
        Node* x = y->left;
        Node* T2=x->right;

        //rotation
        x->right=y;
        y->left=T2;

        //update height
        y->height= 1 + max(getHeight(y->left),getHeight(y->right)); //check y.left and y.right
        x->height= 1 + max(getHeight(x->left),getHeight(x->right));

        return x; //return new node
    }

    Node* leftRotate(Node* y){
        Node* x= y->right;
        Node* T2=x->left;

        //rotate
        x->left=y;
        y->right=T2;

        //update height
        y->height= 1 + max(getHeight(y->left),getHeight(y->right));
        x->height= 1 + max(getHeight(x->left),getHeight(x->right));

        return x; //new root
    }

    //insert
    Node* add(Node* node, int key){ //node=root
        if(node==nullptr){
            return new Node(key);
        }

        if(key<node->key){
            node->left=add(node->left,key);
        }
        else if(key>node->key){
            node->right=add(node->right,key);
        }
        else return node; //duplicate not allowed

        //update height
        node->height=1 + max(getHeight(node->left),getHeight(node->right));

        int balanceFactor = getBF(node);

        //RR
        if(balanceFactor < -1 && key>node->right->key){
            return leftRotate(node);
        }

        //LL
        if(balanceFactor > 1 && key<node->left->key){
            return rightRotate(node);
        }

        //RL
        if(balanceFactor < -1 && key<node->right->key){
            node->right=rightRotate(node->right); //Convert in RR
            return leftRotate(node); //perform RR
        }

        //LR
        if(balanceFactor > 1 && key>node->left->key){
            node->left=leftRotate(node->left); //Convert in LL
            return rightRotate(node); //perform LL
        }

        return node;
    }


    void inOrder(Node* node){
        if(node==nullptr) return;
        
        inOrder(node->left);
        cout<<node->key<<" ";
        inOrder(node->right);
    }

    public:
        AVL():root(nullptr){}

        void insert(int key){
            root=add(root,key);
        }
        void display(){
            inOrder(root);
        }
};

int main(){
    AVL a;

    a.insert(10);
    a.insert(20);
    a.insert(30);
    a.insert(40);
    a.insert(50);
    a.insert(25);

	cout << "In-Order Traversal of the AVL tree: ";
	a.display();
	cout << endl;
}