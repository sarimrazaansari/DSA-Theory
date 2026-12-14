#include <iostream>
using namespace std;

class Node{
    public:
        int value;
        Node*left, *right;

        Node(int v):value(v){
            left=right=nullptr;
        }
};

class Tree{
    Node* root;

    public:
        Tree(){root=nullptr;}

        void insert(int value){
            Node* newNode= new Node(value);

            if(root==nullptr){
                root=newNode;
                return;
            }

            Node* queue[100]; int front=0,rear=0;

            queue[rear++]=root;

            while(front<rear){
                Node* curr= queue[front++];

                if(curr->left==nullptr){
                    curr->left=newNode;
                    return;
                }
                queue[rear++]=curr->left;

                if(curr->right==nullptr){
                    curr->right=newNode;
                    return;
                }
                queue[rear++]=curr->right;

            }

        }

        void deleteDeepest(Node* node, Node* deepest){
            if(node==nullptr) return;

            if(node->left==deepest){
                node->left=nullptr;
                delete deepest;
                return;
            }
            else if(node->right==deepest){
                node->right=nullptr;
                delete deepest;
                return;
            }

            deleteDeepest(node->left,deepest);
            deleteDeepest(node->right,deepest);
        }

        void remove(int key){
            if(root==nullptr) return;
            Node* target=nullptr, *deepest=nullptr;

            Node* q[100]; int front=0,rear=0;

            q[rear++]=root;

            while(front<rear){
                Node* curr=q[front++];

                if(curr->value==key) target=curr;
                if(curr->left!=nullptr) q[rear++]=curr->left;
                if(curr->right!=nullptr) q[rear++]=curr->right;

                deepest=curr;
            }

            if(target==nullptr) return;
            if(target==deepest){
                deleteDeepest(root,deepest);
                return;
            }

            target->value=deepest->value;
            deleteDeepest(root,deepest);

        }

        void preOrder(Node* current){
            if(current==nullptr) return;

            // root left right

            cout<<current->value<<" ";
            preOrder(current->left);
            preOrder(current->right);
        }

        void inOrder(Node* current){
            if(current==nullptr) return;

            // left root right

            inOrder(current->left);
            cout<<current->value<<" ";
            inOrder(current->right);
        }
        void postOrder(Node* current){
            if(current==nullptr) return;

            // left right root

            postOrder(current->left);
            postOrder(current->right);
            cout<<current->value<<" ";
        }

        void display(){
            cout<<"\n PreOrder :";
            preOrder(root);
            cout<<"\n InOrder :";
            inOrder(root);
            cout<<"\n PostOrder :";
            postOrder(root);

            cout<<endl;
        }

        void clear(Node* current)
        {
            if (current == nullptr)
                return;

            clear(current->left);
            clear(current->right);
            delete current;
        }

        ~Tree(){
            clear(root);
        }
};

int main()
{
    Tree t;

    t.insert(10);
    t.insert(20);
    t.insert(30);
    t.insert(40);
    t.insert(50);

    cout << "Binary Tree Traversals:\n";
    t.display();

    cout << "\nDelete 30:\n";
    t.remove(30);
    t.display();

    return 0;
}