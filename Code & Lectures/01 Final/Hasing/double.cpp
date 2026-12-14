#include <iostream>
using namespace std;

# define R 7

class Node{
    public:
        int key, value;
    bool deleted;
        Node(int k, int v){
            key=k; value=v; deleted=false;
        }
};

class Double{
    Node** table;
    int size;
    int count;

    int hash1(int key){
        return key% size;
    }
    int hash2(int key){
        return R-key%R;
    }

    int doubleHash(int key, int i){
        return (hash1(key)+i*hash2(key))%size;
    }

    bool loadFactor(){
        return ((1.0)*count/size)>0.7;
    }

    void resize(int newSize) {
        Node** newTable = new Node*[newSize]();
        int newCount = 0;
        
        for (int i = 0; i < size; i++) {
            Node* curr = table[i];
            if (curr == nullptr) continue;
        
            if (curr->deleted) {
                delete curr;
                continue;
            }
        
            int h1 = curr->key % newSize;
            int h2 = R - (curr->key % R);
        
            for (int j = 0; j < newSize; j++) {
                int idx = (h1 + j * h2) % newSize;
                if (newTable[idx] == nullptr) {
                    newTable[idx] = curr;
                    newCount++;
                    break;
                }
            }
        }
    
        delete[] table;
        table = newTable;
        size = newSize;
        count = newCount;
    }

    public:
        Double(){
            size=11;
            table=new Node*[size]();
            count=0;
        }

        void insert(int key, int value){
            for(int i = 0; i<size; i++){
                int idx= doubleHash(key,i);

                if(table[idx]==nullptr || table[idx]->deleted==true){
                    table[idx]=new Node(key,value);
                    count++;
                    return;
                }

            }

            if(loadFactor()) resize(size*2);
        }

        void remove(int key){
            for (int i = 0; i < size; i++){
                int idx=doubleHash(key,i);

                if(table[idx]!=nullptr && table[idx]->deleted==false && table[idx]->key==key ){
                    table[idx]->deleted=true;
                    count--;
                    return;
                }
            }
        }

        void print() {
            for (int i = 0; i < size; i++) {
                if (table[i] != nullptr && !table[i]->deleted) {
                    cout << i << ": "
                         << table[i]->key << ", "
                         << table[i]->value << endl;
                }
                else {
                    cout << i << ": Empty\n";
                }
            }
        }

        ~Double() {
        for (int i = 0; i < size; i++) {
            delete table[i];
        }

        delete[] table;
    }

};

int main() {
    Double ht;

    ht.insert(20, 10);
    ht.insert(34, 20);
    ht.insert(45, 30);
    ht.insert(70, 40);
    ht.insert(56, 50);

    ht.print();

    ht.remove(34);

    cout << "\nAfter removal:\n";
    ht.print();
}