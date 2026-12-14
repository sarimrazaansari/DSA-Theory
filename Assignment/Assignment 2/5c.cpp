#include <iostream>
using namespace std;

class Job {
public:
    char name[10];
    int priority;
    int arrival;

    Job() {
        priority = 0;
        arrival = 0;
    }
};

class PriorityQueue {
private:
    Job heap[100];
    int size;
    int counter;

    bool smaller(Job a, Job b) {
        if (a.priority < b.priority)
            return true;

        if (a.priority == b.priority &&
            a.arrival < b.arrival)
            return true;

        return false;
    }

    void swap(Job &a, Job &b) {
        Job temp = a;
        a = b;
        b = temp;
    }

    void siftUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;

            if (smaller(heap[index], heap[parent])) {
                swap(heap[index], heap[parent]);
                index = parent;
            }
            else {
                break;
            }
        }
    }

    void siftDown(int index) {
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;

            if (left < size &&
                smaller(heap[left], heap[smallest]))
                smallest = left;

            if (right < size &&
                smaller(heap[right], heap[smallest]))
                smallest = right;

            if (smallest == index)
                break;

            swap(heap[index], heap[smallest]);
            index = smallest;
        }
    }

public:
    PriorityQueue() {
        size = 0;
        counter = 0;
    }

    void push(const char job[], int priority) {
        if (size == 100)
            return;

        Job temp;

        int i = 0;

        while (job[i] != '\0' && i < 9) {
            temp.name[i] = job[i];
            i++;
        }

        temp.name[i] = '\0';

        temp.priority = priority;
        temp.arrival = ++counter;

        heap[size] = temp;

        siftUp(size);

        size++;
    }

    void pop() {
        if (size == 0)
            return;

        cout << heap[0].name << endl;

        heap[0] = heap[size - 1];
        size--;

        if (size > 0)
            siftDown(0);
    }

    void peek() {
        if (size == 0)
            cout << "Queue is empty\n";
        else
            cout << heap[0].name << endl;
    }
};

int main() {
    PriorityQueue pq;

    pq.push("J1", 3);
    pq.push("J2", 1);
    pq.push("J3", 2);

    pq.pop();

    pq.push("J4", 1);
    pq.push("J5", 3);

    pq.pop();
    pq.pop();

    pq.push("J6", 2);

    pq.pop();
    pq.pop();
    pq.pop();

    return 0;
}