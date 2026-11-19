#include <iostream>
using namespace std;

class AccessCode {
private:
    int digits[50];
    int selected[50];

    int size;
    int n;
    int target;
    int total;

    void generate(int start, int depth, int sum) {

        if (depth == n) {
            if (sum == target) {
                for (int i = 0; i < n; i++)
                    cout << selected[i];

                cout << endl;

                total++;
            }

            return;
        }

        for (int i = start; i < size; i++) {

            if (sum + digits[i] > target)
                break;

            selected[depth] = digits[i];

            generate(
                i + 1,
                depth + 1,
                sum + digits[i]
            );
        }
    }

public:
    void input() {
        cout << "Enter number of allowed digits: ";
        cin >> size;

        cout << "Enter allowed digits in increasing order:\n";

        for (int i = 0; i < size; i++)
            cin >> digits[i];

        cout << "Enter required code length: ";
        cin >> n;

        cout << "Enter target sum: ";
        cin >> target;

        total = 0;
    }

    void solve() {
        cout << "\nValid access codes:\n";

        generate(0, 0, 0);

        if (total == 0)
            cout << "No valid combination exists.\n";

        cout << "\nTotal combinations: "
             << total << endl;
    }
};

int main() {
    AccessCode code;

    code.input();
    code.solve();

    return 0;
}