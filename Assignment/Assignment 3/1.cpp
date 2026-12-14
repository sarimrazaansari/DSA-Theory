#include <iostream>
#include <string>
using namespace std;

int digitSum(string roll)
{
    int s = 0;
    for (int i = 0; i < (int)roll.length(); i++)
        if (roll[i] >= '0' && roll[i] <= '9') s += roll[i] - '0';
    return s;
}

bool isPrime(int n)
{
    if (n < 2) return false;
    for (int i = 2; i * i <= n; i++)
        if (n % i == 0) return false;
    return true;
}

int nextPrime(int n)
{
    n++;
    while (!isPrime(n)) n++;
    return n;
}

void radixSortByLength(string words[], int n)
{
    int len[50];
    int order[50];
    int out[50];
    int maxLen = 0;
    for (int i = 0; i < n; i++)
    {
        len[i] = (int)words[i].length();
        order[i] = i;
        if (len[i] > maxLen) maxLen = len[i];
    }
    for (int exp = 1; maxLen / exp > 0; exp *= 10)
    {
        int count[10] = {0};
        for (int i = 0; i < n; i++) count[(len[order[i]] / exp) % 10]++;
        for (int d = 1; d < 10; d++) count[d] += count[d - 1];
        for (int i = n - 1; i >= 0; i--)
        {
            int d = (len[order[i]] / exp) % 10;
            out[--count[d]] = order[i];
        }
        for (int i = 0; i < n; i++) order[i] = out[i];
    }
    string temp[50];
    for (int i = 0; i < n; i++) temp[i] = words[order[i]];
    for (int i = 0; i < n; i++) words[i] = temp[i];
}

class HashTable
{
private:
    string* slots;
    bool* used;
    int* probes;
    int size;
    int count;
    int S;

    int keyOf(string w) const
    {
        int k = S;
        for (int i = 0; i < (int)w.length(); i++) k += (int)w[i];
        return k;
    }

    int place(string w, string* sl, bool* us, int* pr, int sz) const
    {
        int key = keyOf(w);
        int h1 = key % sz;
        int h2 = 7 - (key % 7);
        for (int i = 0; i < sz; i++)
        {
            int idx = (h1 + i * h2) % sz;
            if (!us[idx])
            {
                sl[idx] = w;
                us[idx] = true;
                pr[idx] = i + 1;
                return idx;
            }
        }
        return -1;
    }

    void resize()
    {
        int newSize = nextPrime(2 * size);
        string* ns = new string[newSize];
        bool* nu = new bool[newSize];
        int* np = new int[newSize];
        for (int i = 0; i < newSize; i++)
        {
            nu[i] = false;
            np[i] = 0;
        }
        for (int i = 0; i < size; i++)
            if (used[i]) place(slots[i], ns, nu, np, newSize);
        delete[] slots;
        delete[] used;
        delete[] probes;
        slots = ns;
        used = nu;
        probes = np;
        size = newSize;
        cout << "Load factor exceeded 0.7. Table resized to " << size << " and rehashed\n";
    }

public:
    HashTable(int sz, int s)
    {
        size = sz;
        S = s;
        count = 0;
        slots = new string[size];
        used = new bool[size];
        probes = new int[size];
        for (int i = 0; i < size; i++)
        {
            used[i] = false;
            probes[i] = 0;
        }
    }

    ~HashTable()
    {
        delete[] slots;
        delete[] used;
        delete[] probes;
    }

    bool insert(string w)
    {
        if (count >= size)
        {
            cout << "Table is full\n";
            return false;
        }
        int idx = place(w, slots, used, probes, size);
        if (idx == -1)
        {
            cout << "Could not place " << w << "\n";
            return false;
        }
        count++;
        cout << w << " inserted at index " << idx << " with " << probes[idx] << " probe(s)\n";
        if ((double)count / size > 0.7) resize();
        return true;
    }

    void search(string w) const
    {
        int key = keyOf(w);
        int h1 = key % size;
        int h2 = 7 - (key % 7);
        for (int i = 0; i < size; i++)
        {
            int idx = (h1 + i * h2) % size;
            if (!used[idx]) break;
            if (slots[idx] == w)
            {
                cout << w << " found at index " << idx << " after " << (i + 1) << " probe(s)\n";
                return;
            }
        }
        cout << w << ": not memorized\n";
    }

    void display() const
    {
        cout << "\nIndex\tWord\t\tLength\tProbes\n";
        for (int i = 0; i < size; i++)
            if (used[i])
                cout << i << "\t" << slots[i] << "\t\t" << slots[i].length() << "\t" << probes[i] << "\n";
        cout << "Table size: " << size << "\n";
        cout << "Total words: " << count << "\n";
        cout << "Load factor: " << (double)count / size << "\n";
    }
};

int main()
{
    string roll = "25K-0064";
    int S = digitSum(roll);
    string words[10] = {"Kindness", "Politeness", "Understandable", "Empathy", "Knowledge",
                        "Gratitude", "Patience", "Righteous", "Appreciate", "Easy"};

    radixSortByLength(words, 10);
    cout << "S = " << S << "\nWords after radix sort by length:\n";
    for (int i = 0; i < 10; i++) cout << words[i] << " (" << words[i].length() << ")\n";

    HashTable ht(20, S);
    cout << "\nInsertion:\n";
    for (int i = 0; i < 10; i++) ht.insert(words[i]);

    ht.display();

    cout << "\nSearch results:\n";
    ht.search("Empathy");
    ht.search("Courage");
    return 0;
}