#include <iostream>
using namespace std;

const int cap=100;
const int EMPT=-1;

int tree[cap];

void initArray(){
    for (int i = 0; i < cap; i++)
    {
        tree[i]=EMPT;
    }
    
}

void insert(int value){
    for (int i = 0; i < cap; i++){
        if(tree[i]==EMPT){
            tree[i]=value;
            return;
        }
    }
    cout<<"Tree is full"<<endl;
}

bool search(int value){
    for (int i = 0; i < cap; i++)
    {
        if(tree[i]==value) return true;
    }
    return false;
    
}

void remove(int value){
    int target=EMPT,deepest=EMPT;
    for (int i = 0; i < cap; i++)
    {
        if(tree[i]==value && target==EMPT) target=i;
        if(tree[i]!=EMPT) deepest=i;
    }

    if (target == -1 || deepest == -1) return;

    tree[target]=tree[deepest];
    tree[deepest]=EMPT;
    
}

void preOrder(int index){
    if(index>=cap || tree[index]==EMPT) return;

    cout<<tree[index]<<" ";
    preOrder(2*index +1);
    preOrder(2*index +2);
}

int main() {
    initArray();

    insert(10);
    insert(25);
    insert(5);
    insert(3);
    insert(12);
    insert(24);
    insert(30);

    remove(10);
    cout << "Preorder Traversal: ";
    preOrder(0);

    cout << "\n\nSearching for 12: ";
    cout<<search(12)<<endl;

    cout << "Searching for 50: ";
    cout<<search(50)<<endl;


    return 0;
}