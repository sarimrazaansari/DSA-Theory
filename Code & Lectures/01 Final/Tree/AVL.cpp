#include <iostream>
using namespace std;

class Node{
    public:
        int value;
        Node* left, *right;
        int height;

        Node(int v){
            value=v;
            left=right=nullptr;
            height=1;
        }
};

class AVL{
    Node* root;

    int getHeight(Node* node){
        if(node==nullptr) return 0;
        return node->height;
    }

    void updateHeight(Node* node){
        node->height= 1 + max(getHeight(node->left),getHeight(node->right));
    }

    int BF(Node* node){
        if(node==nullptr) return 0;
        return getHeight(node->left)-getHeight(node->right);
    }

    Node* rightRotate(Node* y){  //ll
        Node* x=y->left;
        Node* T2=x->right;

        x->right=y;
        y->left=T2;

        updateHeight(x);
        updateHeight(y);

        return x;
    }

    Node* leftRotate(Node* y){
        Node* x= y->right;
        Node* T2= x->left;

        x->left=y;
        y->right=T2;

        updateHeight(x);
        updateHeight(y);

        return x;
    }

    Node* add(Node* root, int value){
        if(root==nullptr) return new Node(value);
        else if (value<root->value) root->left=add(root->left,value);
        else if(value>root->value) root->right=add(root->right,value);

        else return root;

        updateHeight(root);
        
        int bf=BF(root);

        if(bf>1){
            if(value<root->left->value) return rightRotate(root);
            else{
                root->left=leftRotate(root->left);
                return rightRotate(root);
            }
        }
        else if(bf<-1){
            if(value>root->right->value) return leftRotate(root);
            else{
                root->right=rightRotate(root->right);
                return leftRotate(root);
            }
        }

        return root;
    }

    
    Node* remove(Node* root, int value){
        if(root==nullptr) return root;

        if(value<root->value) root->left=remove(root->left,value);
        else if(value>root->value) root->right=remove(root->right,value);

        else{
            if(root->left==nullptr){
                Node* temp= root->right;
                delete root;
                root=temp;
            }
            else if(root->right==nullptr){
                Node* temp= root->left;
                delete root;
                root=temp;
            }

            else{
                Node* IS=root->right;

                while(IS->left!=nullptr) IS=IS->left;
                
                root->value=IS->value;
                root->right=remove(root->right,IS->value);
            }

        }
    
        updateHeight(root);

        int bf=BF(root);

        if(bf>1){
            if(BF(root->left)>=0) return rightRotate(root);
            else{
                root->left=leftRotate(root->left);
                return rightRotate(root);
            }
        }
        else if(bf<-1){
            if(BF(root->right)<=0) return leftRotate(root);
            else{
                root->right=rightRotate(root->right);
                return leftRotate(root);
            }
        }

        return root;
    
    }

    void inOrder(Node* root){
        if(root==nullptr) return;

        inOrder(root->left);
        cout<<root->value<<" ";
        inOrder(root->right);
    }

    public:
        AVL():root(nullptr){}

        void insert(int key){
            root=add(root,key);
        }
        void deletes(int key){
            root=remove(root,key);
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

	cout << "\nIn-Order Traversal of the AVL tree (After deletion): ";
    a.deletes(30);
    a.display();

}