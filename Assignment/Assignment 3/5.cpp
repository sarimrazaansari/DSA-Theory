#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int MAXN = 12;
const int INF = 1000000;

int N, T, L;
int adj[MAXN][MAXN];
int credits[MAXN];
int isCore[MAXN];
int preMask[MAXN];
int dp[1 << MAXN];
int parentMask[1 << MAXN];
int credSum[1 << MAXN];

void clearGraph()
{
    for (int i = 0; i < MAXN; i++)
        for (int j = 0; j < MAXN; j++) adj[i][j] = 0;
}

void generateRandom()
{
    clearGraph();
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++)
            if (rand() % 100 < 35) adj[i][j] = 1;
    for (int i = 0; i < N; i++)
    {
        credits[i] = rand() % L + 1;
        isCore[i] = rand() % 2;
    }
}

void loadSample()
{
    N = 5;
    T = 15;
    L = 8;
    clearGraph();
    int c[5] = {5, 4, 4, 4, 2};
    int t[5] = {1, 1, 0, 1, 0};
    for (int i = 0; i < 5; i++)
    {
        credits[i] = c[i];
        isCore[i] = t[i];
    }
    adj[0][1] = 1;
    adj[0][3] = 1;
}

void buildMasks()
{
    for (int j = 0; j < N; j++)
    {
        preMask[j] = 0;
        for (int i = 0; i < N; i++)
            if (adj[i][j]) preMask[j] |= (1 << i);
    }
}

void displayCourses()
{
    cout << "ID\tCredits\tType\tPrerequisites\n";
    for (int i = 0; i < N; i++)
    {
        cout << (i + 1) << "\t" << credits[i] << "\t" << (isCore[i] ? "Core" : "Elective") << "\t";
        bool any = false;
        for (int k = 0; k < N; k++)
        {
            if (adj[k][i])
            {
                cout << (k + 1) << " ";
                any = true;
            }
        }
        if (!any) cout << "None";
        cout << "\n";
    }
}

void plan()
{
    int full = 1 << N;
    for (int mask = 0; mask < full; mask++)
    {
        credSum[mask] = 0;
        for (int i = 0; i < N; i++)
            if ((mask >> i) & 1) credSum[mask] += credits[i];
        dp[mask] = INF;
        parentMask[mask] = -1;
    }

    int required = 0;
    for (int i = 0; i < N; i++)
        if (isCore[i]) required |= (1 << i);
    for (int j = N - 1; j >= 0; j--)
        if ((required >> j) & 1) required |= preMask[j];

    dp[0] = 0;
    for (int mask = 0; mask < full; mask++)
    {
        if (dp[mask] >= INF) continue;
        int avail = 0;
        for (int i = 0; i < N; i++)
            if (!((mask >> i) & 1) && (preMask[i] & mask) == preMask[i]) avail |= (1 << i);
        int sub = avail;
        while (sub > 0)
        {
            if (credSum[sub] <= L)
            {
                int nm = mask | sub;
                if (dp[mask] + 1 < dp[nm])
                {
                    dp[nm] = dp[mask] + 1;
                    parentMask[nm] = mask;
                }
            }
            sub = (sub - 1) & avail;
        }
    }

    int best = -1;
    for (int mask = 0; mask < full; mask++)
    {
        if (dp[mask] >= INF) continue;
        if ((mask & required) != required) continue;
        if (credSum[mask] < T) continue;
        if (best == -1 || dp[mask] < dp[best] || (dp[mask] == dp[best] && credSum[mask] < credSum[best]))
            best = mask;
    }

    if (best == -1)
    {
        cout << "No valid plan exists\n";
        return;
    }

    int path[MAXN + 1];
    int len = 0;
    int cur = best;
    while (cur != 0)
    {
        path[len++] = cur;
        cur = parentMask[cur];
    }

    for (int sem = 1; sem <= len; sem++)
    {
        int now = path[len - sem];
        int prev = (sem == 1) ? 0 : path[len - sem + 1];
        int taken = now ^ prev;
        cout << "Semester " << sem << ": ";
        for (int i = 0; i < N; i++)
            if ((taken >> i) & 1) cout << (i + 1) << " ";
        cout << "(" << credSum[taken] << " credits)\n";
    }
    cout << "Total credits completed: " << credSum[best] << "\n";
    cout << "Credits above T: " << credSum[best] - T << "\n";
}

int main()
{
    srand((unsigned)time(0));
    int choice;
    cout << "1. Sample test case\n2. Random graph\nChoice: ";
    cin >> choice;
    if (choice == 1)
    {
        loadSample();
    }
    else
    {
        cout << "Enter T: ";
        cin >> T;
        cout << "Enter L: ";
        cin >> L;
        cout << "Enter N (1 to 12): ";
        cin >> N;
        if (N < 1 || N > MAXN)
        {
            cout << "N must be between 1 and 12\n";
            return 0;
        }
        generateRandom();
    }
    buildMasks();
    displayCourses();
    cout << "\nT = " << T << ", L = " << L << ", N = " << N << "\n\n";
    plan();
    return 0;
}