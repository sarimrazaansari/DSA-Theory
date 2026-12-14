#include <iostream>
using namespace std;

class Maze {
private:
    int n;
    int grid[20][20];
    bool visited[20][20];
    char path[500];
    int pathLength;
    int totalPaths;

    int dr[4] = {1, 0, -1, 0};
    int dc[4] = {0, 1, 0, -1};

    char direction[4] = {'D', 'R', 'U', 'L'};

    void solve(int row, int col) {
        if (row < 0 || row >= n ||
            col < 0 || col >= n)
            return;

        if (grid[row][col] == 1 ||
            visited[row][col])
            return;

        if (row == n - 1 && col == n - 1) {
            path[pathLength] = '\0';

            cout << path << endl;

            totalPaths++;
            return;
        }

        visited[row][col] = true;

        for (int i = 0; i < 4; i++) {
            int newRow = row + dr[i];
            int newCol = col + dc[i];

            path[pathLength] = direction[i];
            pathLength++;

            solve(newRow, newCol);

            pathLength--;
        }

        visited[row][col] = false;
    }

public:
    void input() {
        cout << "Enter grid size: ";
        cin >> n;

        cout << "Enter grid (0 = empty, 1 = obstacle):\n";

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cin >> grid[i][j];
                visited[i][j] = false;
            }
        }

        pathLength = 0;
        totalPaths = 0;
    }

    void displayPaths() {
        if (grid[0][0] == 1 ||
            grid[n - 1][n - 1] == 1) {
            cout << "No valid path exists.";
            return;
        }

        cout << "\nAll possible paths:\n";

        solve(0, 0);

        if (totalPaths == 0)
            cout << "No valid path exists.";

        cout << "\nTotal paths: " << totalPaths;
    }
};

int main() {
    Maze maze;

    maze.input();
    maze.displayPaths();

    return 0;
}