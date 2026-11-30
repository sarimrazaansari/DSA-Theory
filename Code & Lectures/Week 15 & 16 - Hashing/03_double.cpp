#include <iostream>
using namespace std;

class Entry {
public:
    int key, value;
    bool deleted;

    Entry(int k, int v) {
        key = k;
        value = v;
        deleted = false;
    }
};

class HashTable {
private:
    static const int SIZE = 11;
    Entry** table;

    int hash1(int key) {
        return key % SIZE;
    }

    int hash2(int key) {
        return 7 - (key % 7);       //closest prome no. to 11
    }

    int doubleHash(int key, int i) {
        return (hash1(key) + i * hash2(key)) % SIZE;
    }

public:
    HashTable() {
        table = new Entry*[SIZE]();
    }

    void insert(int key, int value) {
        int i = 0;
        int index;

        while (i < SIZE) {
            index = doubleHash(key, i);

            if (table[index] == nullptr || table[index]->deleted) {
                table[index] = new Entry(key, value);
                return;
            }

            i++;
        }

        cout << "Table Full\n";
    }

    int search(int key) {
        for (int i = 0; i < SIZE; i++) {
            int index = doubleHash(key, i);

            if (table[index] == nullptr) {
                return -1;
            }

            if (!table[index]->deleted && table[index]->key == key) {
                return table[index]->value;
            }
        }

        return -1;
    }

    void remove(int key) {
        for (int i = 0; i < SIZE; i++) {
            int index = doubleHash(key, i);

            if (table[index] == nullptr) {
                return;
            }

            if (!table[index]->deleted && table[index]->key == key) {
                table[index]->deleted = true;
                return;
            }
        }
    }

    void print() {
        for (int i = 0; i < SIZE; i++) {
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

    ~HashTable() {
        for (int i = 0; i < SIZE; i++) {
            delete table[i];
        }

        delete[] table;
    }
};

int main() {
    HashTable ht;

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