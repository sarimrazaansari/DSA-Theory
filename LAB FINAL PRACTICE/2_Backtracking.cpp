
#include <iostream>
using namespace std;

#define N 6

class Vehicle {
public:
    int id;
    int category;
    int priority;
    int size;
    int restricted;
};

class Parking {
    Vehicle v[N];

    int floor[N];
    int slot[N];

    int capacity[3][2] = {
        {1, 2},
        {2, 3},
        {1, 3}
    };

    bool valid(int index, int f, int s) {
        if (v[index].size > capacity[f][s - 1])
            return false;

        for (int i = 0; i < index; i++) {

            if (floor[i] == f && slot[i] == s)
                return false;

            if (v[i].category == v[index].category &&
                slot[i] == s)
                return false;

            if (v[index].restricted == v[i].id &&
                floor[i] == f)
                return false;

            if (v[i].restricted == v[index].id &&
                floor[i] == f)
                return false;
        }

        return true;
    }

    bool solve(int index) {
        if (index == N)
            return true;

        for (int f = 0; f < 3; f++) {
            for (int s = 1; s <= 2; s++) {

                if (valid(index, f, s)) {

                    floor[index] = f;
                    slot[index] = s;

                    if (solve(index + 1))
                        return true;

                    floor[index] = -1;
                    slot[index] = -1;
                }
            }
        }

        return false;
    }

public:
    void input() {
        for (int i = 0; i < N; i++) {
            cout << "\nVehicle ID, category, priority, size, restricted ID: ";
            cin >> v[i].id
                >> v[i].category
                >> v[i].priority
                >> v[i].size
                >> v[i].restricted;

            floor[i] = -1;
            slot[i] = -1;
        }
    }

    void arrange() {
        // Higher priority vehicles are processed first.
        for (int i = 0; i < N - 1; i++) {
            for (int j = 0; j < N - i - 1; j++) {
                if (v[j].priority < v[j + 1].priority) {
                    Vehicle temp = v[j];
                    v[j] = v[j + 1];
                    v[j + 1] = temp;
                }
            }
        }

        if (solve(0)) {
            cout << "\nValid parking allocation:\n";

            for (int i = 0; i < N; i++) {
                cout << "Vehicle " << v[i].id
                     << " -> Floor " << floor[i] + 1
                     << ", Slot " << slot[i] << endl;
            }
        }
        else {
            cout << "No valid allocation exists!\n";
        }
    }
};

int main() {
    Parking p;

    p.input();
    p.arrange();

    return 0;
}
