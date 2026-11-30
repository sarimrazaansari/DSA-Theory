
#include <iostream>
using namespace std;

class Artifact {
public:
    int number, year, value;
    int category;

    Artifact(int n, int y, int v, int c) {
        number = n;
        year = y;
        value = v;
        category = c;
    }
};

class Node {
public:
    Artifact data;
    Node* left;
    Node* right;

    Node(Artifact a) : data(a) {
        left = right = nullptr;
    }
};

class Museum {
    Node* root;

    Node* insert(Node* node, Artifact a) {
        if (node == nullptr)
            return new Node(a);

        if (a.number < node->data.number)
            node->left = insert(node->left, a);
        else if (a.number > node->data.number)
            node->right = insert(node->right, a);
        else
            cout << "Duplicate artifact number!\n";

        return node;
    }

    Node* findMin(Node* node) {
        while (node->left != nullptr)
            node = node->left;

        return node;
    }

    Node* remove(Node* node, int number) {
        if (node == nullptr)
            return nullptr;

        if (number < node->data.number)
            node->left = remove(node->left, number);

        else if (number > node->data.number)
            node->right = remove(node->right, number);

        else {
            if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                return temp;
            }

            if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            Node* temp = findMin(node->right);
            node->data = temp->data;
            node->right = remove(node->right, temp->data.number);
        }

        return node;
    }

    void display(Node* node) {
        if (node == nullptr)
            return;

        display(node->left);

        cout << "Number: " << node->data.number
             << " Year: " << node->data.year
             << " Value: " << node->data.value
             << " Category: " << node->data.category << endl;

        display(node->right);
    }

    void searchConditions(Node* node, int year, int value) {
        if (node == nullptr)
            return;

        searchConditions(node->left, year, value);

        if (node->data.year < year &&
            node->data.value > value) {
            cout << "Artifact: " << node->data.number << endl;
        }

        searchConditions(node->right, year, value);
    }

    void removeCategory(Node* node, int category) {
        if (node == nullptr)
            return;

        removeCategory(node->left, category);
        removeCategory(node->right, category);

        if (node->data.category == category)
            root = remove(root, node->data.number);
    }

    void oldest(Node* node, int& year, int& number) {
        if (node == nullptr)
            return;

        if (node->data.year < year) {
            year = node->data.year;
            number = node->data.number;
        }

        oldest(node->left, year, number);
        oldest(node->right, year, number);
    }

    void mostValuable(Node* node, int& value, int& number) {
        if (node == nullptr)
            return;

        if (node->data.value > value) {
            value = node->data.value;
            number = node->data.number;
        }

        mostValuable(node->left, value, number);
        mostValuable(node->right, value, number);
    }

public:
    Museum() {
        root = nullptr;
    }

    void add(Artifact a) {
        root = insert(root, a);
    }

    void deleteCategory(int category) {
        removeCategory(root, category);
    }

    void search(int year, int value) {
        searchConditions(root, year, value);
    }

    void show() {
        display(root);
    }

    void showOldest() {
        int year = 999999, number = -1;
        oldest(root, year, number);

        if (number != -1)
            cout << "Oldest artifact: " << number
                 << " Year: " << year << endl;
    }

    void showValuable() {
        int value = -1, number = -1;
        mostValuable(root, value, number);

        if (number != -1)
            cout << "Most valuable artifact: " << number
                 << " Value: " << value << endl;
    }
};

int main() {
    Museum m;

    int n;
    cout << "Number of artifacts: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        int no, year, value, category;

        cin >> no >> year >> value >> category;

        m.add(Artifact(no, year, value, category));
    }

    cout << "\nOriginal collection:\n";
    m.show();

    int year, value;
    cout << "\nEnter year and minimum value: ";
    cin >> year >> value;

    cout << "\nMatching artifacts:\n";
    m.search(year, value);

    int category;
    cout << "\nCategory to remove: ";
    cin >> category;

    m.deleteCategory(category);

    cout << "\nAfter category removal:\n";
    m.show();

    int no, y, v, c;
    cout << "\nEnter new artifact (number year value category): ";
    cin >> no >> y >> v >> c;

    int minYear, minValue;
    cout << "Enter minimum acceptable year and value: ";
    cin >> minYear >> minValue;

    if (y >= minYear && v >= minValue)
        m.add(Artifact(no, y, v, c));
    else
        cout << "Artifact does not meet criteria!\n";

    cout << "\nOldest artifact:\n";
    m.showOldest();

    cout << "\nMost valuable artifact:\n";
    m.showValuable();

    return 0;
}
