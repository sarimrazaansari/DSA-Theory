#include <iostream>
using namespace std;

class Entry {
public:
    int key, value;

    Entry(int k, int v) {
        key = k;
        value = v;
    }
};

class HashTable {
private:
    static const int SIZE = 10;
    Entry** table;

    int hashFunc(int key) {
        return key % SIZE;
    }

public:
    HashTable() {
        table = new Entry*[SIZE]();
    }

    void insert(int key, int value) {
        int index = hashFunc(key);

        for (int i = 0; i < SIZE; i++){
            int pos = (index + i) % SIZE;

            if (table[pos] == nullptr) {
                table[pos] = new Entry(key, value);
                return;
            }

            if (table[pos]->key == key) {   //update value of existing key
                table[pos]->value = value;
                return;
            }
        }

        cout << "Table Full\n";
    }

    int search(int key) {
        int index = hashFunc(key);

        for (int i = 0; i < SIZE; i++) {
            int pos = (index + i) % SIZE;

            if (table[pos] == nullptr) {
                return -1;
            }

            if (table[pos]->key == key) {
                return table[pos]->value;
            }
        }

        return -1;
    }

    void remove(int key) {
        int index = hashFunc(key);

        for (int i = 0; i < SIZE; i++) {
            int pos = (index + i) % SIZE;

            if (table[pos] == nullptr) {
                return;
            }

            if (table[pos]->key == key) {
                delete table[pos];
                table[pos] = nullptr;
                return;
            }
        }
    }

    void print() {
        for (int i = 0; i < SIZE; i++) {
            if (table[i] != nullptr) {
                cout << i << ": "
                     << table[i]->key << ", "
                     << table[i]->value << endl;
            }
            else {
                cout << i << ": Empty\n";
            }
        }
    }

    ~HashTable() {
        for (int i = 0; i < SIZE; i++) {
            delete table[i];
        }

        delete[] table;
    }
};

int main() {
    HashTable ht;

    ht.insert(0, 10);
    ht.insert(2, 20);
    ht.insert(11, 30);

    ht.print();

    cout << "\nSearch 2: " << ht.search(2) << endl;

    ht.remove(2);

    cout << "\nAfter removal:\n";
    ht.print();
}