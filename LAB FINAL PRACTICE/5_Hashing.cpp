
#include <iostream>
using namespace std;

#define SIZE 20

class Agent {
public:
    int id;
    int area;
    int deliveries;
    bool occupied;

    Agent() {
        occupied = false;
    }
};

class Delivery {
    Agent table[SIZE];
    int count;

    int hashFunc(int id) {
        return id % SIZE;
    }

    int searchIndex(int id) {
        int index = hashFunc(id);

        for (int i = 0; i < SIZE; i++) {
            int pos = (index + i) % SIZE;

            if (!table[pos].occupied)
                return -1;

            if (table[pos].id == id)
                return pos;
        }

        return -1;
    }

public:
    Delivery() {
        count = 0;
    }

    void insert(int id, int area, int deliveries) {
        if (count == SIZE) {
            cout << "Hash table full!\n";
            return;
        }

        if (searchIndex(id) != -1) {
            cout << "Duplicate ID!\n";
            return;
        }

        int index = hashFunc(id);

        for (int i = 0; i < SIZE; i++) {
            int pos = (index + i) % SIZE;

            if (!table[pos].occupied) {
                table[pos].id = id;
                table[pos].area = area;
                table[pos].deliveries = deliveries;
                table[pos].occupied = true;

                count++;

                cout << "Agent registered!\n";
                return;
            }
        }
    }

    void average() {
        if (count == 0)
            return;

        int total = 0;

        for (int i = 0; i < SIZE; i++) {
            if (table[i].occupied)
                total += table[i].deliveries;
        }

        cout << "Average deliveries: "
             << (float)total / count << endl;
    }

    void performance(int minimum) {
        cout << "\nEligible agents:\n";

        for (int i = 0; i < SIZE; i++) {
            if (table[i].occupied &&
                table[i].deliveries >= minimum) {

                cout << "ID: " << table[i].id
                     << " Deliveries: "
                     << table[i].deliveries << endl;
            }
        }
    }

    void registerNew(int id, int area, int deliveries,
                     int minimum) {

        if (deliveries >= minimum)
            insert(id, area, deliveries);
        else
            cout << "Performance requirement not met!\n";
    }

    void topAgents(int k) {
        bool selected[SIZE] = {false};

        cout << "\nTop " << k << " agents:\n";

        for (int j = 0; j < k && j < count; j++) {
            int best = -1;

            for (int i = 0; i < SIZE; i++) {
                if (table[i].occupied && !selected[i]) {

                    if (best == -1 ||
                        table[i].deliveries >
                        table[best].deliveries) {

                        best = i;
                    }
                }
            }

            if (best == -1)
                break;

            selected[best] = true;

            cout << "ID: " << table[best].id
                 << " Deliveries: "
                 << table[best].deliveries << endl;
        }
    }
};

int main() {
    Delivery d;

    int n;

    cout << "Number of agents: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        int id, area, deliveries;

        cin >> id >> area >> deliveries;

        d.insert(id, area, deliveries);
    }

    d.average();

    int minimum;
    cout << "\nMinimum deliveries for eligibility: ";
    cin >> minimum;

    d.performance(minimum);

    int id, area, deliveries;

    cout << "\nEnter new agent ID, area, deliveries: ";
    cin >> id >> area >> deliveries;

    d.registerNew(id, area, deliveries, minimum);

    int k;
    cout << "\nHow many top agents? ";
    cin >> k;

    d.topAgents(k);

    return 0;
}
