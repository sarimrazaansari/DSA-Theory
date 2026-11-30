#include <iostream>
using namespace std;

class Entry{
    public:
        int key, value;
        Entry* next;

        Entry(int k,int v):key(k),value(v){next=nullptr;}
};

class Hashtable{
    int size, count;
    Entry** table;

    int hashFunc(int key){
        return key % size;
    }

    double loadFactor(){
        return 1.0* count/size;
    }

    void resize(int newSize){
        Entry** newTable=new Entry*[newSize]();

        for(int i =0; i<size; i++){
            Entry* curr = table[i];

            while (curr != nullptr){
                Entry* temp=curr->next;
                int newIndex=curr->key % newSize;

                curr->next=newTable[newIndex];  //attaching if any content of newTable
                newTable[newIndex]=curr;   //we r just moving entire LL to particular index and make new head of that index

                curr=temp;
            }
        }
        delete[] table;
        table=newTable;
        size=newSize;
    }

public:
    Hashtable(){
        size=10;
        count=0;
        table=new Entry*[size]();
    }

    void insert(int key,int value){ //key is just code-word like thing while value is actually value
        int index= key%size;

        Entry* Node = new Entry(key,value);

        Node->next = table[index];
        table[index] = Node;

        count++;

        if(loadFactor()>0.7) resize(size*2); 


    }

    int search(int key){
        int index= key%size;

        Entry* temp= table[index];
        while (temp){
            if(temp->key==key) return temp->value;
            temp=temp->next;
        }
        return -1;
    }

    void remove(int key){
        int index= key% size;

        Entry* temp=table[index];
        Entry* prev=nullptr;
        while(temp!=nullptr && temp->key!=key){ 
            prev=temp;
            temp=temp->next; 
        }
        if(temp==nullptr) return;

        if(prev==nullptr) table[index]=temp->next;

        prev->next=temp->next;

        delete temp;
        count--;
    }

    void print() {
        for (int i = 0; i < size; i++) {
            cout << i << ": ";

            Entry* curr = table[i];

            while (curr != nullptr) {
                cout << "(" << curr->key << "," << curr->value << ") -> ";
                curr = curr->next;
            }

            cout << "NULL\n";
        }
    }
    ~Hashtable(){
        for (int i = 0; i < size; i++)
        {
            Entry* temp=table[i];
            while(temp){
                Entry* next= temp->next;
                delete temp;
                temp=next;
            }
        }
        delete[] table;
    }

};

int main() {
    Hashtable ht;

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