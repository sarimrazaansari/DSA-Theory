#include <iostream>
using namespace std;

class Student {
public:
    int id;
    char name[30];
    char department[30];
    float cgpa;
    char award[20];
};

class MeritList {
private:
    Student students[100];
    int count;

    void merge(int left, int mid, int right) {
        Student temp[100];

        int i = left;
        int j = mid + 1;
        int k = left;

        while (i <= mid && j <= right) {
            if (students[i].cgpa >= students[j].cgpa) {
                temp[k++] = students[i++];
            }
            else {
                temp[k++] = students[j++];
            }
        }

        while (i <= mid)
            temp[k++] = students[i++];

        while (j <= right)
            temp[k++] = students[j++];

        for (int x = left; x <= right; x++)
            students[x] = temp[x];
    }

    void mergeSort(int left, int right) {
        if (left >= right)
            return;

        int mid = left + (right - left) / 2;

        mergeSort(left, mid);
        mergeSort(mid + 1, right);

        merge(left, mid, right);
    }

public:
    MeritList() {
        count = 0;
    }

    void addStudent(int id, const char name[],
                    const char department[], float cgpa) {
        if (count == 100)
            return;

        Student &s = students[count];

        s.id = id;
        s.cgpa = cgpa;

        int i = 0;

        while (i < 29 && name[i] != '\0') {
            s.name[i] = name[i];
            i++;
        }

        s.name[i] = '\0';

        i = 0;

        while (i < 29 && department[i] != '\0') {
            s.department[i] = department[i];
            i++;
        }

        s.department[i] = '\0';

        count++;
    }

    void sortStudents() {
        if (count > 1)
            mergeSort(0, count - 1);
    }

    void assignAwards() {
        for (int i = 0; i < count; i++) {

            if (students[i].cgpa == 4.00) {
                int j = 0;

                while ("Rector's List"[j] != '\0') {
                    students[i].award[j] = "Rector's List"[j];
                    j++;
                }

                students[i].award[j] = '\0';
            }

            else if (students[i].cgpa >= 3.50) {
                int j = 0;

                while ("Dean's List"[j] != '\0') {
                    students[i].award[j] = "Dean's List"[j];
                    j++;
                }

                students[i].award[j] = '\0';
            }

            else {
                students[i].award[0] = 'N';
                students[i].award[1] = 'o';
                students[i].award[2] = 'n';
                students[i].award[3] = 'e';
                students[i].award[4] = '\0';
            }
        }
    }

    void display() {
        cout << "\nFINAL MERIT LIST\n";

        for (int i = 0; i < count; i++) {
            cout << "\nID: " << students[i].id;
            cout << "\nName: " << students[i].name;
            cout << "\nDepartment: " << students[i].department;
            cout << "\nCGPA: " << students[i].cgpa;
            cout << "\nAward: " << students[i].award;
            cout << "\n------------------\n";
        }
    }
};

int main() {
    MeritList list;

    list.addStudent(101, "Sarim", "AI", 4.00);
    list.addStudent(102, "Ahmed", "CS", 3.50);
    list.addStudent(103, "Sara", "SE", 3.80);
    list.addStudent(104, "Usman", "AI", 3.20);
    list.addStudent(105, "Ayesha", "CS", 3.70);
    list.addStudent(106, "Hamza", "SE", 3.40);
    list.addStudent(107, "Zain", "AI", 3.60);
    list.addStudent(108, "Hassan", "CS", 4.00);
    list.addStudent(109, "Fatima", "SE", 3.30);
    list.addStudent(110, "Bilal", "AI", 3.50);

    list.addStudent(111, "Mariam", "CS", 3.80);
    list.addStudent(112, "Saad", "SE", 3.10);
    list.addStudent(113, "Hira", "AI", 3.70);
    list.addStudent(114, "Danish", "CS", 3.60);
    list.addStudent(115, "Noor", "SE", 3.95);
    list.addStudent(116, "Taha", "AI", 3.20);
    list.addStudent(117, "Laiba", "CS", 3.85);
    list.addStudent(118, "Soha", "SE", 3.50);
    list.addStudent(119, "Raza", "AI", 3.30);
    list.addStudent(120, "Zoya", "CS", 3.75);

    list.addStudent(121, "Ammar", "SE", 3.65);
    list.addStudent(122, "Areeba", "AI", 3.45);
    list.addStudent(123, "Kashif", "CS", 3.95);
    list.addStudent(124, "Sana", "SE", 3.55);
    list.addStudent(125, "Farhan", "AI", 3.25);
    list.addStudent(126, "Iqra", "CS", 3.80);
    list.addStudent(127, "Talha", "SE", 3.15);
    list.addStudent(128, "Muneeb", "AI", 3.65);
    list.addStudent(129, "Anum", "CS", 3.40);
    list.addStudent(130, "Waleed", "SE", 3.85);

    list.sortStudents();
    list.assignAwards();
    list.display();

    return 0;
}