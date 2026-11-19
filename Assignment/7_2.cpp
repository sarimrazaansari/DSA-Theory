#include <iostream>
using namespace std;

class Parcel {
public:
    unsigned int trackingNumber;
    char sender[50];
    char destination[50];
    int regionCode;
};

class ParcelList {
private:
    class Node {
    public:
        Parcel data;
        Node* next;

        Node(const Parcel& p) {
            data = p;
            next = NULL;
        }
    };

    Node* head;
    Node* tail;

    Node* merge(Node* left, Node* right) {
        Node* mergedHead = NULL;
        Node* mergedTail = NULL;

        while (left != NULL && right != NULL) {
            Node* selected;

            if (left->data.regionCode <= right->data.regionCode) {
                selected = left;
                left = left->next;
            }
            else {
                selected = right;
                right = right->next;
            }

            selected->next = NULL;

            if (mergedHead == NULL) {
                mergedHead = selected;
                mergedTail = selected;
            }
            else {
                mergedTail->next = selected;
                mergedTail = selected;
            }
        }

        if (left != NULL) {
            if (mergedHead == NULL)
                mergedHead = left;
            else
                mergedTail->next = left;
        }

        if (right != NULL) {
            if (mergedHead == NULL)
                mergedHead = right;
            else
                mergedTail->next = right;
        }

        return mergedHead;
    }

    Node* mergeSort(Node* start) {
        if (start == NULL || start->next == NULL)
            return start;

        Node* slow = start;
        Node* fast = start->next;

        while (fast != NULL && fast->next != NULL) {
            slow = slow->next;
            fast = fast->next->next;
        }

        Node* secondHalf = slow->next;
        slow->next = NULL;

        Node* left = mergeSort(start);
        Node* right = mergeSort(secondHalf);

        return merge(left, right);
    }

public:
    ParcelList() {
        head = NULL;
        tail = NULL;
    }

    void addParcel(const Parcel& p) {
        Node* newNode = new Node(p);

        if (head == NULL) {
            head = newNode;
            tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    void sortByRegionCode() {
        head = mergeSort(head);

        tail = head;

        while (tail != NULL && tail->next != NULL)
            tail = tail->next;
    }

    void display() {
        Node* current = head;

        cout << "\nSORTED PARCELS\n";

        while (current != NULL) {
            cout << "\nTracking Number: "
                 << current->data.trackingNumber;

            cout << "\nSender: "
                 << current->data.sender;

            cout << "\nDestination: "
                 << current->data.destination;

            cout << "\nRegion Code: "
                 << current->data.regionCode;

            cout << "\n--------------------\n";

            current = current->next;
        }
    }

    ~ParcelList() {
        Node* current = head;

        while (current != NULL) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
    }
};

int main() {
    ParcelList list;

    int n;
    cout << "Enter number of parcels: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        Parcel p;

        cout << "\nEnter tracking number: ";
        cin >> p.trackingNumber;

        cout << "Enter sender name: ";
        cin >> p.sender;

        cout << "Enter destination: ";
        cin >> p.destination;

        cout << "Enter region code: ";
        cin >> p.regionCode;

        list.addParcel(p);
    }

    list.sortByRegionCode();

    list.display();

    return 0;
}