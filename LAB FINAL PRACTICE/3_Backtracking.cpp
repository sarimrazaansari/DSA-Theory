
#include <iostream>
using namespace std;

class Security {
    int code[5];
    bool used[10];
    int target;

    int forbidden[10][2];
    int forbiddenCount;

    bool isForbidden() {
        for (int i = 0; i < forbiddenCount; i++) {

            bool first = false;
            bool second = false;

            for (int j = 0; j < 5; j++) {
                if (code[j] == forbidden[i][0])
                    first = true;

                if (code[j] == forbidden[i][1])
                    second = true;
            }

            if (first && second)
                return true;
        }

        return false;
    }

    bool solve(int index, int sum) {
        if (index == 5) {
            if (sum == target && !isForbidden())
                return true;

            return false;
        }

        for (int d = 0; d <= 9; d++) {

            if (used[d])
                continue;

            if (index == 0 && d == 0)
                continue;

            if (sum + d > target)
                continue;

            code[index] = d;
            used[d] = true;

            if (solve(index + 1, sum + d))
                return true;

            used[d] = false;
        }

        return false;
    }

public:
    void generate() {
        cout << "Enter target sum: ";
        cin >> target;

        cout << "Number of forbidden pairs: ";
        cin >> forbiddenCount;

        for (int i = 0; i < forbiddenCount; i++) {
            cout << "Enter forbidden pair: ";
            cin >> forbidden[i][0] >> forbidden[i][1];
        }

        for (int i = 0; i < 10; i++)
            used[i] = false;

        if (solve(0, 0)) {
            cout << "\nValid code: ";

            for (int i = 0; i < 5; i++)
                cout << code[i];

            cout << endl;
        }
        else {
            cout << "No valid code exists!\n";
        }
    }
};

int main() {
    Security s;
    s.generate();

    return 0;
}
