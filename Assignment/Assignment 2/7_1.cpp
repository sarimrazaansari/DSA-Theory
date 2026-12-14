#include <iostream>
using namespace std;

class Parcel {
public:
    int trackingNumber;
    char sender[50];
    char city[50];
    int region;
};

class Node {
public:
    Parcel data;
    Node* next;

    Node(Parcel p) {
        data = p;
        next = nullptr;
    }
};

class Bucket {
public:
    Node* head;
    Node* tail;

    Bucket() {
        head = nullptr;
        tail = nullptr;
    }

    void add(Node* node) {
        node->next = nullptr;

        if (head == nullptr) {
            head = tail = node;
        }
        else {
            tail->next = node;
            tail = node;
        }
    }
};

class RadixSort {
public:
    static void sort(Node*& head) {
        for (int exp = 1; exp <= 100000000; exp *= 10) {
            Bucket buckets[10];

            Node* current = head;

            while (current != nullptr) {
                Node* next = current->next;

                int digit =
                    (current->data.trackingNumber / exp) % 10;

                buckets[digit].add(current);

                current = next;
            }

            head = nullptr;
            Node* tail = nullptr;

            for (int i = 0; i < 10; i++) {
                if (buckets[i].head == nullptr)
                    continue;

                if (head == nullptr) {
                    head = buckets[i].head;
                }
                else {
                    tail->next = buckets[i].head;
                }

                tail = buckets[i].tail;
            }

            if (tail != nullptr)
                tail->next = nullptr;
        }
    }
};

int main() {
    int numbers[] = {170, 45, 75, 90, 802, 24, 2, 66};

    Node* head = nullptr;
    Node* tail = nullptr;

    for (int i = 0; i < 8; i++) {
        Parcel p;
        p.trackingNumber = numbers[i];

        Node* node = new Node(p);

        if (head == nullptr)
            head = tail = node;
        else {
            tail->next = node;
            tail = node;
        }
    }

    RadixSort::sort(head);

    Node* current = head;

    while (current != nullptr) {
        cout << current->data.trackingNumber << " ";
        current = current->next;
    }

    return 0;
}