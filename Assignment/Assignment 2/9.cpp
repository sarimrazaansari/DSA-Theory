#include <iostream>
using namespace std;

class Seating {
private:
    int row[4];
    int col[4];

    bool usedRow[6];
    bool usedCol[8];

    int total;

    bool safe(int r, int c, int course) {
        if (usedRow[r] || usedCol[c])
            return false;

        if (r == 3 && c == 3)
            return false;

        for (int i = 0; i < course; i++) {
            int rowDiff = row[i] - r;
            int colDiff = col[i] - c;

            if (rowDiff < 0)
                rowDiff = -rowDiff;

            if (colDiff < 0)
                colDiff = -colDiff;

            if (rowDiff == colDiff)
                return false;
        }

        return true;
    }

    void solve(int course) {
        if (course == 4) {
            display();
            total++;
            return;
        }

        int startRow = 0;
        int endRow = 5;

        if (course == 0)
            endRow = 0;

        for (int r = startRow; r <= endRow; r++) {
            for (int c = 0; c < 8; c++) {

                if (safe(r, c, course)) {

                    row[course] = r;
                    col[course] = c;

                    usedRow[r] = true;
                    usedCol[c] = true;

                    solve(course + 1);

                    usedRow[r] = false;
                    usedCol[c] = false;
                }
            }
        }
    }

    void display() {
        char* courses[4] = {
            (char*)"Programming",
            (char*)"Database Systems",
            (char*)"Operating Systems",
            (char*)"Computer Networks"
        };

        cout << "\nArrangement " << total + 1 << "\n";

        for (int i = 0; i < 4; i++) {
            cout << courses[i]
                 << " -> (" << row[i]
                 << "," << col[i] << ")\n";
        }
    }

public:
    Seating() {
        total = 0;

        for (int i = 0; i < 6; i++)
            usedRow[i] = false;

        for (int i = 0; i < 8; i++)
            usedCol[i] = false;
    }

    void generate() {
        solve(0);

        cout << "\nTotal valid arrangements: "
             << total << endl;
    }
};

int main() {
    Seating s;

    s.generate();

    return 0;
}