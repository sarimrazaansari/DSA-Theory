
#include <iostream>
using namespace std;

#define MAX 100

class Student {
public:
    int roll;
    int marks;
    int semester;
    int department;
};

class Examination {
    Student s[MAX];
    int count;

public:
    Examination() {
        count = 0;
    }

    void insert(Student x) {
        if (count == MAX)
            return;

        int i = count - 1;

        while (i >= 0 && s[i].roll > x.roll) {
            s[i + 1] = s[i];
            i--;
        }

        s[i + 1] = x;
        count++;
    }

    void departmentAverage() {
        for (int d = 1; d <= 5; d++) {
            int total = 0, students = 0;

            for (int i = 0; i < count; i++) {
                if (s[i].department == d) {
                    total += s[i].marks;
                    students++;
                }
            }

            if (students > 0) {
                cout << "Department " << d
                     << " Average: "
                     << (float)total / students << endl;
            }
        }
    }

    void reEvaluation() {
        cout << "\nStudents requiring re-evaluation:\n";

        for (int i = 0; i < count; i++) {

            if (s[i].marks >= 35 &&
                s[i].marks <= 40 &&
                s[i].semester >= 2) {

                cout << "Roll: " << s[i].roll << endl;
            }
        }
    }

    void correction(int roll, int newMarks) {
        for (int i = 0; i < count; i++) {
            if (s[i].roll == roll) {
                s[i].marks = newMarks;
                cout << "Marks updated!\n";
                return;
            }
        }

        cout << "Student not found!\n";
    }

    void sortPerformance() {
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {

                if (s[j].marks < s[j + 1].marks) {
                    Student temp = s[j];
                    s[j] = s[j + 1];
                    s[j + 1] = temp;
                }
            }
        }
    }

    void display() {
        cout << "\nStudent Records:\n";

        for (int i = 0; i < count; i++) {
            cout << "Roll: " << s[i].roll
                 << " Marks: " << s[i].marks
                 << " Semester: " << s[i].semester
                 << " Department: " << s[i].department
                 << endl;
        }
    }

    bool verifyRollOrder() {
        for (int i = 0; i < count - 1; i++) {
            if (s[i].roll > s[i + 1].roll)
                return false;
        }

        return true;
    }
};

int main() {
    Examination e;

    int n;
    cout << "Enter number of students: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        Student x;

        cout << "Enter roll, marks, semester, department: ";
        cin >> x.roll >> x.marks
            >> x.semester >> x.department;

        e.insert(x);
    }

    cout << "\nDepartment-wise performance:\n";
    e.departmentAverage();

    e.reEvaluation();

    int roll, marks;
    cout << "\nEnter roll number and corrected marks: ";
    cin >> roll >> marks;

    e.correction(roll, marks);

    e.sortPerformance();

    cout << "\nRecords sorted by performance:\n";
    e.display();

    if (e.verifyRollOrder())
        cout << "Roll order is valid!\n";
    else
        cout << "Roll order is not valid!\n";

    return 0;
}
