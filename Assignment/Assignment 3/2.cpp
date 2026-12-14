#include <iostream>
#include <string>
using namespace std;

struct Node
{
    string model;
    int sell;
    int buy;
    int height;
    Node* left;
    Node* right;
};

int heightOf(Node* n)
{
    return n == nullptr ? 0 : n->height;
}

int maxOf(int a, int b)
{
    return a > b ? a : b;
}

void updateHeight(Node* n)
{
    n->height = 1 + maxOf(heightOf(n->left), heightOf(n->right));
}

int balanceOf(Node* n)
{
    return n == nullptr ? 0 : heightOf(n->left) - heightOf(n->right);
}

Node* rotateRight(Node* y)
{
    Node* x = y->left;
    Node* t = x->right;
    x->right = y;
    y->left = t;
    updateHeight(y);
    updateHeight(x);
    return x;
}

Node* rotateLeft(Node* x)
{
    Node* y = x->right;
    Node* t = y->left;
    y->left = x;
    x->right = t;
    updateHeight(x);
    updateHeight(y);
    return y;
}

int compareKey(int s1, string m1, int s2, string m2)
{
    if (s1 != s2) return s1 < s2 ? -1 : 1;
    if (m1 < m2) return -1;
    if (m1 > m2) return 1;
    return 0;
}

Node* rebalance(Node* n)
{
    updateHeight(n);
    int bf = balanceOf(n);
    if (bf > 1)
    {
        if (balanceOf(n->left) >= 0)
        {
            cout << "  Rotation LL performed at " << n->model << " (" << n->sell << ")\n";
            return rotateRight(n);
        }
        cout << "  Rotation LR performed at " << n->model << " (" << n->sell << ")\n";
        n->left = rotateLeft(n->left);
        return rotateRight(n);
    }
    if (bf < -1)
    {
        if (balanceOf(n->right) <= 0)
        {
            cout << "  Rotation RR performed at " << n->model << " (" << n->sell << ")\n";
            return rotateLeft(n);
        }
        cout << "  Rotation RL performed at " << n->model << " (" << n->sell << ")\n";
        n->right = rotateRight(n->right);
        return rotateLeft(n);
    }
    return n;
}

Node* newNode(string m, int sell, int buy)
{
    Node* n = new Node;
    n->model = m;
    n->sell = sell;
    n->buy = buy;
    n->height = 1;
    n->left = nullptr;
    n->right = nullptr;
    return n;
}

Node* insertNode(Node* r, string m, int sell, int buy)
{
    if (r == nullptr) return newNode(m, sell, buy);
    int c = compareKey(sell, m, r->sell, r->model);
    if (c < 0) r->left = insertNode(r->left, m, sell, buy);
    else r->right = insertNode(r->right, m, sell, buy);
    return rebalance(r);
}

Node* minNode(Node* r)
{
    while (r->left != nullptr) r = r->left;
    return r;
}

Node* removeNode(Node* r, int sell, string m)
{
    if (r == nullptr) return r;
    int c = compareKey(sell, m, r->sell, r->model);
    if (c < 0) r->left = removeNode(r->left, sell, m);
    else if (c > 0) r->right = removeNode(r->right, sell, m);
    else
    {
        if (r->left == nullptr || r->right == nullptr)
        {
            Node* t = r->left != nullptr ? r->left : r->right;
            delete r;
            return t;
        }
        Node* s = minNode(r->right);
        r->model = s->model;
        r->sell = s->sell;
        r->buy = s->buy;
        r->right = removeNode(r->right, s->sell, s->model);
    }
    return rebalance(r);
}

bool findExact(Node* r, int sell, string m)
{
    while (r != nullptr)
    {
        int c = compareKey(sell, m, r->sell, r->model);
        if (c == 0) return true;
        r = c < 0 ? r->left : r->right;
    }
    return false;
}

bool findAnyWithPrice(Node* r, int sell, string& out)
{
    while (r != nullptr)
    {
        if (sell < r->sell) r = r->left;
        else if (sell > r->sell) r = r->right;
        else
        {
            out = r->model;
            return true;
        }
    }
    return false;
}

int rangeSearch(Node* r, int lo, int hi)
{
    if (r == nullptr) return 0;
    int found = 0;
    if (lo <= r->sell) found += rangeSearch(r->left, lo, hi);
    if (r->sell >= lo && r->sell <= hi)
    {
        cout << r->model << "\t" << r->sell << "\t" << r->buy << "\n";
        found++;
    }
    if (hi >= r->sell) found += rangeSearch(r->right, lo, hi);
    return found;
}

void inorderPrint(Node* n)
{
    if (n == nullptr) return;
    inorderPrint(n->left);
    cout << n->model << "\t" << n->sell << "\t" << n->buy << "\t" << n->height << "\t" << balanceOf(n) << "\n";
    inorderPrint(n->right);
}

int countNodes(Node* n)
{
    if (n == nullptr) return 0;
    return 1 + countNodes(n->left) + countNodes(n->right);
}

void printStructure(Node* n, int depth)
{
    if (n == nullptr) return;
    printStructure(n->right, depth + 1);
    for (int i = 0; i < depth; i++) cout << "        ";
    cout << n->sell << " " << n->model << "\n";
    printStructure(n->left, depth + 1);
}

void destroy(Node* n)
{
    if (n == nullptr) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

class LaptopTree
{
private:
    Node* root;

public:
    LaptopTree()
    {
        root = nullptr;
    }

    ~LaptopTree()
    {
        destroy(root);
    }

    void addLaptop(string m, int sell, int buy)
    {
        cout << "Insert " << m << " (sell " << sell << ", buy " << buy << ")\n";
        if (buy > sell)
        {
            cout << "  Rejected: purchase price is greater than selling price\n";
            return;
        }
        if (findExact(root, sell, m))
        {
            cout << "  Rejected: duplicate model and selling price\n";
            return;
        }
        root = insertNode(root, m, sell, buy);
    }

    void deleteByPrice(int sell)
    {
        int deleted = 0;
        string m;
        while (findAnyWithPrice(root, sell, m))
        {
            root = removeNode(root, sell, m);
            deleted++;
        }
        if (deleted == 0) cout << "Selling price " << sell << ": not found\n";
        else cout << "Deleted " << deleted << " record(s) with selling price " << sell << "\n";
    }

    void rangeQuery(int lo, int hi)
    {
        if (lo > hi)
        {
            int t = lo;
            lo = hi;
            hi = t;
            cout << "Bounds were reversed and have been swapped\n";
        }
        cout << "Laptops with selling price in [" << lo << ", " << hi << "]\n";
        cout << "Model\tSell\tBuy\n";
        int f = rangeSearch(root, lo, hi);
        if (f == 0) cout << "No laptops found\n";
    }

    void display()
    {
        cout << "Model\tSell\tBuy\tHeight\tBalance\n";
        inorderPrint(root);
        cout << "Total records: " << countNodes(root) << "\n";
        cout << "Tree height: " << heightOf(root) << "\n";
        cout << "Tree structure (rotated, root at left):\n";
        printStructure(root, 0);
    }
};

int main()
{
    LaptopTree t;
    t.addLaptop("Dell XPS", 100000, 85000);
    t.addLaptop("HP Pavilion", 80000, 70000);
    t.addLaptop("Acer Aspire", 60000, 52000);
    t.addLaptop("Asus ROG", 120000, 100000);
    t.addLaptop("MSI Katana", 140000, 120000);
    t.addLaptop("Lenovo Legion", 110000, 95000);
    t.addLaptop("Dell Inspiron", 70000, 60000);
    t.addLaptop("HP Omen", 120000, 105000);
    t.addLaptop("Acer Nitro", 90000, 78000);
    t.addLaptop("Asus Vivobook", 50000, 43000);
    t.addLaptop("Razer Blade", 150000, 130000);
    t.addLaptop("Apple MacBook", 160000, 140000);

    cout << "\nRejected insertions\n";
    t.addLaptop("Dell XPS", 100000, 85000);
    t.addLaptop("Razer Pro", 130000, 140000);

    cout << "\nTree after all insertions\n";
    t.display();

    cout << "\nRange search with reversed bounds\n";
    t.rangeQuery(130000, 70000);

    cout << "\nBefore deleting 120000\n";
    t.display();
    t.deleteByPrice(120000);
    cout << "\nAfter deleting 120000\n";
    t.display();

    cout << "\nBefore deleting 110000\n";
    t.display();
    t.deleteByPrice(110000);
    cout << "\nAfter deleting 110000\n";
    t.display();

    cout << "\nDeleting a missing price\n";
    t.deleteByPrice(555000);
    return 0;
}