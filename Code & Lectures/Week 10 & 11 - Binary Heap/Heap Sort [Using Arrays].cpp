
#include <iostream>
using namespace std;

class HeapSort {
    int arr[100];
    int size;

public:
    HeapSort() {
        size = 0;
    }

    void insert(int value) {
        arr[size++] = value;
    }

    void heapifyDown(int n, int i) {
        int largest = i;

        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n && arr[left] > arr[largest])
            largest = left;

        if (right < n && arr[right] > arr[largest])
            largest = right;

        if (largest != i) {
            swap(arr[i], arr[largest]);

            heapifyDown(n, largest);
        }
    }

    void sort() {

        // Step 1: Build Max Heap
        for (int i = size / 2 - 1; i >= 0; i--) {
            heapifyDown(size, i);
        }

        // Step 2: Heap Sort
        for (int i = size - 1; i > 0; i--) {

            swap(arr[0], arr[i]);

            heapifyDown(i, 0);
        }
    }

    void display() {
        for (int i = 0; i < size; i++)
            cout << arr[i] << " ";

        cout << endl;
    }
};

int main() {
    HeapSort h;

    h.insert(40);
    h.insert(10);
    h.insert(30);
    h.insert(50);
    h.insert(20);

    cout << "Before Sorting: ";
    h.display();

    h.sort();

    cout << "After Sorting: ";
    h.display();

    return 0;
}
