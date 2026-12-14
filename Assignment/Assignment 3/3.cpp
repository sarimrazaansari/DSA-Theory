#include <iostream>
#include <string>
using namespace std;

struct Course
{
    string code;
    string students[5];
    int count;
};

struct ChainNode
{
    string code;
    string students[5];
    int count;
    ChainNode* next;
};

int digitSum(string code)
{
    int s = 0;
    for (int i = 0; i < (int)code.length(); i++)
        if (code[i] >= '0' && code[i] <= '9') s += code[i] - '0';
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

void swapCourse(Course& a, Course& b)
{
    Course t = a;
    a = b;
    b = t;
}

int partitionCourses(Course* a, int low, int high)
{
    int pivot = a[high].count;
    int i = low - 1;
    for (int j = low; j < high; j++)
    {
        if (a[j].count <= pivot)
        {
            i++;
            swapCourse(a[i], a[j]);
        }
    }
    swapCourse(a[i + 1], a[high]);
    return i + 1;
}

void quickSort(Course* a, int low, int high)
{
    if (low < high)
    {
        int p = partitionCourses(a, low, high);
        quickSort(a, low, p - 1);
        quickSort(a, p + 1, high);
    }
}

class CourseTable
{
private:
    ChainNode** table;
    int size;
    int total;

    void attach(ChainNode** tbl, int sz, ChainNode* node)
    {
        int idx = digitSum(node->code) % sz;
        node->next = nullptr;
        if (tbl[idx] == nullptr)
        {
            tbl[idx] = node;
            return;
        }
        ChainNode* cur = tbl[idx];
        while (cur->next != nullptr) cur = cur->next;
        cur->next = node;
    }

    void resize()
    {
        int newSize = nextPrime(2 * size);
        ChainNode** nt = new ChainNode*[newSize];
        for (int i = 0; i < newSize; i++) nt[i] = nullptr;
        for (int i = 0; i < size; i++)
        {
            ChainNode* cur = table[i];
            while (cur != nullptr)
            {
                ChainNode* nxt = cur->next;
                attach(nt, newSize, cur);
                cur = nxt;
            }
        }
        delete[] table;
        table = nt;
        size = newSize;
        cout << "Load factor exceeded 0.7. Table resized to " << size << " and rehashed\n";
    }

public:
    CourseTable(int sz)
    {
        size = sz;
        total = 0;
        table = new ChainNode*[size];
        for (int i = 0; i < size; i++) table[i] = nullptr;
    }

    ~CourseTable()
    {
        for (int i = 0; i < size; i++)
        {
            ChainNode* cur = table[i];
            while (cur != nullptr)
            {
                ChainNode* nxt = cur->next;
                delete cur;
                cur = nxt;
            }
        }
        delete[] table;
    }

    void insert(string courseCode, string studentsNames[], int studentCount)
    {
        ChainNode* node = new ChainNode;
        node->code = courseCode;
        node->count = studentCount;
        for (int i = 0; i < studentCount; i++) node->students[i] = studentsNames[i];
        attach(table, size, node);
        total++;
        double lf = (double)total / size;
        cout << "Inserted " << courseCode << " at index " << digitSum(courseCode) % size
             << ", load factor = " << lf << "\n";
        if (lf > 0.7) resize();
    }

    void display() const
    {
        for (int i = 0; i < size; i++)
        {
            cout << "Index " << i << ": ";
            if (table[i] == nullptr)
            {
                cout << "empty (nodes: 0)\n";
                continue;
            }
            int nodes = 0;
            ChainNode* cur = table[i];
            while (cur != nullptr)
            {
                cout << cur->code << " [";
                for (int k = 0; k < cur->count; k++)
                {
                    cout << cur->students[k];
                    if (k < cur->count - 1) cout << ", ";
                }
                cout << "]";
                nodes++;
                cur = cur->next;
                if (cur != nullptr) cout << " -> ";
            }
            cout << " (nodes: " << nodes << ")\n";
        }
        cout << "Hash table size: " << size << "\n";
        cout << "Total courses stored: " << total << "\n";
        cout << "Load factor: " << (double)total / size << "\n";
    }
};

void setCourse(Course& c, string code, int count, string s0, string s1 = "", string s2 = "", string s3 = "")
{
    c.code = code;
    c.count = count;
    string names[4] = {s0, s1, s2, s3};
    for (int i = 0; i < count; i++) c.students[i] = names[i];
}

int main()
{
    Course courses[6];
    setCourse(courses[0], "CS1001", 2, "Ali", "Maria");
    setCourse(courses[1], "CS102", 1, "Hassan");
    setCourse(courses[2], "CS103", 2, "Basheer", "Kamran");
    setCourse(courses[3], "CS104", 3, "Abdullah", "Ayesha", "Sana");
    setCourse(courses[4], "CS105", 4, "Fatima", "Saleem", "Saif", "Aftab");
    setCourse(courses[5], "CS502", 2, "Talha", "Khalid");

    quickSort(courses, 0, 5);

    cout << "Courses after quick sort:\n";
    for (int i = 0; i < 6; i++) cout << courses[i].code << " (" << courses[i].count << ")\n";

    CourseTable table(7);
    cout << "\nInsertion:\n";
    for (int i = 0; i < 6; i++) table.insert(courses[i].code, courses[i].students, courses[i].count);

    cout << "\nFinal hash table:\n";
    table.display();
    return 0;
}