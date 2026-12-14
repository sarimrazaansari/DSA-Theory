#include <iostream>
using namespace std;

class Node{
    public:
        int key, value;
        Node* next;

    Node(int k, int v){
        key=k ; value=v;
        next=nullptr;
    }
};



class Chain{
    Node** table;
    int size;
    int count;

    int hashFunc(int key){
        return key % size;
    }

    bool loadFactor(){
        if((1.0*count/size)>0.7) return true;
        return false;
    }

    void resize(int newSize){

        Node** newTable= new Node*[newSize]();

        for (int i = 0; i < size; i++){
            Node* curr= table[i];

            while(curr!=nullptr){
                Node* next= curr->next;

                int newIdx=curr->key%newSize;

                curr->next=newTable[newIdx];
                newTable[newIdx]=curr;

                curr=next;
            }
        }
        delete[] table;

        table=newTable;
        size=newSize;
    }

    public:
        Chain(){
            size=10;
            count=0;
            table=new Node*[size]();
        }
        
        void insert(int key, int value){

            int idx=hashFunc(key);

            Node* newNode= new Node(key,value);

            newNode->next=table[idx];
            table[idx]=newNode;

            count++;

            if(loadFactor()) resize(size*2);
        }

        void remove(int key){
            int idx= key%size;

            if(table[idx]==nullptr) return;

            Node* temp= table[idx];
            
            while(temp->next!=nullptr && temp->next->key!=key){
                temp=temp->next;
            }

            if(temp==nullptr || temp->next==nullptr) return;

            Node* toDelete=temp->next;
            temp->next=temp->next->next;
            delete toDelete;

            count--;

        }

        int search(int key){
            int idx= key%size;

            Node* temp=table[idx];

            while(temp!=nullptr && temp->key!=key) temp=temp->next;

            if(temp==nullptr) return -1;
            return temp->value;

        }

        void print() {
        for (int i = 0; i < size; i++) {
            cout << i << ": ";

            Node* curr = table[i];

            while (curr != nullptr) {
                cout << "(" << curr->key << "," << curr->value << ") -> ";
                curr = curr->next;
            }

            cout << "NULL\n";
        }
    }

    ~Chain(){
        for (int i = 0; i < size; i++)
        {
            Node* temp=table[i];
            while(temp){
                Node* next= temp->next;
                delete temp;
                temp=next;
            }
        }
        delete[] table;
    }

};


int main() {
    Chain ht;

    ht.insert(0, 10);
    ht.insert(10, 20);
    ht.insert(20, 40);
    ht.insert(29, 30);

    ht.print();

    cout << "Search 20: " << ht.search(20) << endl;

    ht.remove(10);

    cout << "\nAfter removal:\n";
    ht.print();
}