#include <iostream>
using namespace std;

class Entry{
    public:
        int key, value;
        bool deleted;
        
        Entry(int k, int v):key(k),value(v),deleted(false){};

};

class Table{
    int size;
    Entry** table;

    bool isPrime(int n) {
        if (n < 2) return false;

        for (int i = 2; i * i <= n; i++) {
            if (n % i == 0)
                return false;
        }

        return true;
    }
    
    int getPrime(int size) {
        int p = size - 1;

        while (p >= 2) {
            if (isPrime(p))
                return p;

            p--;
        }

        return -1;
    }

    int hash1(int key){
        return key%size;
    }

    int hash2(int key){
        int prime= getPrime(size);

        return prime- (key%prime);
    }

    int doubleHash(int key, int i){
        return (hash1(key) + i*hash2(key)) % size;
    }

public:

    Table(int s):size(s){
        table= new Entry*[size]();
    }

    void insert(int key,int value){
        
        for (int i = 0; i < size; i++){
            int index= doubleHash(key,i);
            
            if(table[index]==nullptr || table[index]->deleted==true){
                table[index]=new Entry(key,value);
                return;
            }

            if(table[index]->key==key){
                table[index]->value=value;
                return;
            }


        }
        cout<<"FULL\n";
    }

    int search(int key){
        for (int i = 0; i < size; i++){
            int index=doubleHash(key,i);

            if(table[index]==nullptr) return -1;

            if(table[index]->deleted==false && table[index]->key==key){
                return table[index]->value;
            }
            
        }
        return -1;
    }
    
    void remove(int key){
        for (int i = 0; i < size; i++){
            int index=doubleHash(key,i);

            if(table[index]==nullptr) return;

            if(table[index]->deleted==false && table[index]->key==key){
                table[index]->deleted=true;
                return; //no need delete we will overwrite above during insert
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

    ~Table() {
        for (int i = 0; i < size; i++) {
            delete table[i];
        }

        delete[] table;
    }
};

int main() {
    Table ht(11);

    ht.insert(20, 10);
    ht.insert(34, 20);
    ht.insert(45, 30);
    ht.insert(70, 40);
    ht.insert(56, 50);

    ht.print();

    cout << "\nSearch 34: " << ht.search(34) << endl;

    ht.remove(34);

    cout << "\nAfter removal:\n";
    ht.print();
}