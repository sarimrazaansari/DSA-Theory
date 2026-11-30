#include <iostream>
using namespace std;

//entry is storing pointer

class Entry {
public:
    int key, value;
    Entry* next;

    Entry(int k, int v) {
        key = k;
        value = v;
        next = nullptr;
    }
};

class HashTable {
private:
    static const int SIZE = 10;
    int size, count;
    Entry** table;      //table is also stroring pointer of table //array of entry

    int hashFunc(int key) {
        return key % size;
    }

    double loadFactor() {
        return 1.0 * count / size; //1.0 convert to double(float) 
    }

    void resize(int newSize) {
        Entry** newTable = new Entry*[newSize]();

        //Rehashing
        //checking all index elemnt then update
        for (int i = 0; i < size; i++) {    //table traverse
            Entry* curr = table[i]; //curr->head

            while (curr != nullptr) {   //have to traverse all LL
                Entry* temp = curr->next;   //preserving next elemnt cuz curr is changign
                int newIndex = curr->key % newSize;

                curr->next = newTable[newIndex]; // Connect current node to old head
                newTable[newIndex] = curr;  //make curr new head

                curr = temp;    //traverse
            }
        }

        delete[] table;
        table = newTable;
        size = newSize;
    }

public:
    HashTable() {
        size = SIZE;
        count = 0;  //total entry of table
        table = new Entry*[size]();
    }

    void insert(int key, int value) {
        int index = hashFunc(key);

        Entry* node = new Entry(key, value);

        if (table[index] == nullptr) {
            table[index] = node;
        }
        else {
            Entry* curr = table[index]; //curr= head

            while (curr->next != nullptr) {
                curr = curr->next;
            }

            curr->next = node;
        }

        count++;

        if (loadFactor() > 0.7) {
            resize(size * 2);
        }
    }

    int search(int key) {
        int index = hashFunc(key);
        Entry* curr = table[index];

        while (curr != nullptr) {
            if (curr->key == key) {
                return curr->value;
            }

            curr = curr->next;
        }

        return -1;
    }

    void remove(int key) {
        int index = hashFunc(key);

        Entry* curr = table[index]; //head
        Entry* prev = nullptr;

        while (curr != nullptr && curr->key != key) {
            prev = curr;
            curr = curr->next;
        }

        if (curr == nullptr) return;

        if (prev == nullptr) { //if head to be deleted
            table[index] = curr->next;
        }
        else {
            prev->next = curr->next;
        }

        delete curr;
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

    ~HashTable() {
        for (int i = 0; i < size; i++) {
            Entry* curr = table[i];

            while (curr != nullptr) {
                Entry* next = curr->next;
                delete curr;
                curr = next;
            }
        }

        delete[] table;
    }
};

int main() {
    HashTable ht;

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