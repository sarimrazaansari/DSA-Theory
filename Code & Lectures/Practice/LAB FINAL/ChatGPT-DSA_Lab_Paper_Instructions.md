# DSA Lab Paper Instructions

#### You:
tomorrow is my DSA final lab paper, these are structions sent by my miss

#### You:
tomorrow is my DSA final lab paper, these are structions sent by my miss
Dear Students,

The Lab Final Exam will cover all concepts taught throughout the course. However, you are advised to pay special attention to the following important topics:

- Trees: BST and AVL
- Graphs
- Backtracking
- Hashing

Make sure to revise all concepts and practice their implementation thoroughly. Do not skip any topic.

explain everything

- 📎 Practice Tasks.pdf

#### ChatGPT:
# DSA Final Lab Exam - Complete Preparation Guide

(Exam tomorrow) (30 November 2026) (C++ implementation focus)

Your teacher has given you two important things\:

1. **Exam instructions\:** The entire course is included, with special emphasis on Trees (BST and AVL), Graphs, Backtracking and Hashing.
2. **Practice Tasks PDF\:** Six real-world scenarios that test whether you can identify the correct data structure, select an algorithm and implement it.

I would prepare you for this exam in two layers\:

- **Layer 1\:** Understand every important concept and know how to implement it.
- **Layer 2\:** Learn how to recognize which concept a scenario is testing and solve it.

One important thing: your practice PDF describes requirements, not the exact data structures to use. So I will distinguish what the questions explicitly require from the likely DSA concepts they are testing.

---

# 1\. Understand your practice paper first

Here is how I would interpret the six practice tasks.

| Task | Scenario              | Main skills involved                                               |
| ---- | --------------------- | ------------------------------------------------------------------ |
| 1    | Museum artifacts      | Searching, filtering, insertion, deletion, finding minimum/maximum |
| 2    | Parking allocation    | Backtracking, constraint satisfaction                              |
| 3    | Security access codes | Backtracking, permutations, pruning                                |
| 4    | Student results       | Sorting, searching, filtering, updating records                    |
| 5    | Delivery agents       | Hashing, records, statistics, performance filtering                |
| 6    | Cinema reservations   | Hashing, insertion, duplicate detection, deletion, updating        |

Notice something important\:

**Tasks 2 and 3 are particularly recognizable as backtracking problems. Tasks 5 and 6 strongly suggest hashing.**

Task 1 and Task 4 can involve multiple data structures or algorithms. Don't assume a particular implementation unless your teacher specifies it.

Let's learn the concepts from scratch.

---

# 2\. Trees - BST (Binary Search Tree)

(Very important)

A tree is a non-linear data structure consisting of nodes connected through edges.

Unlike arrays and linked lists, trees represent hierarchical relationships.

## 2.1 Basic terminology

Consider this tree\:

```text
          50
         /  \
        30   70
       / \   / \
      20 40 60 80
```

Understand these terms\:

| Term    | Meaning                         |
| ------- | ------------------------------- |
| Root    | First node (50)                 |
| Parent  | Node having children            |
| Child   | Node connected below a parent   |
| Leaf    | Node having no children         |
| Sibling | Nodes sharing the same parent   |
| Edge    | Connection between two nodes    |
| Height  | Longest downward path to a leaf |
| Subtree | A node and its descendants      |

For example\:

- 50 is the root.
- 30 and 70 are children of 50.
- 20, 40, 60 and 80 are leaves.
- 30 and 70 are siblings.

## 2.2 What is a BST?

BST stands for Binary Search Tree.

It follows three rules\:

1. Every node can have at most two children.
2. Values smaller than a node go to its left.
3. Values greater than a node go to its right.

```text
          50
         /  \
        30   70
       / \   / \
      20 40 60 80
```

For every node\:

$$
Left < Root < Right
$$

This property makes searching efficient.

## 2.3 BST implementation in C++

Let's build a BST using a class, pointers and recursion.

```cpp
#include <iostream>
using namespace std;

class BST {
    class Node {
    public:
        int data;
        Node* left;
        Node* right;

        Node(int value) {
            data = value;
            left = NULL;
            right = NULL;
        }
    };

    Node* root;

    Node* insert(Node* node, int value) {
        if (node == NULL)
            return new Node(value);

        if (value < node->data)
            node->left = insert(node->left, value);

        else if (value > node->data)
            node->right = insert(node->right, value);

        return node;
    }

    bool search(Node* node, int value) {
        if (node == NULL)
            return false;

        if (node->data == value)
            return true;

        if (value < node->data)
            return search(node->left, value);

        return search(node->right, value);
    }

    void inorder(Node* node) {
        if (node == NULL)
            return;

        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

public:
    BST() {
        root = NULL;
    }

    void insert(int value) {
        root = insert(root, value);
    }

    bool search(int value) {
        return search(root, value);
    }

    void display() {
        inorder(root);
    }
};

int main() {
    BST tree;

    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);

    tree.display();

    cout << "\n" << tree.search(40);
}
```

### Understand insertion with a dry run

Insert\:

```text
50, 30, 70, 20, 40
```

**Step 1\:** Insert 50.

Tree is empty, so 50 becomes root.

```text
50
```

**Step 2\:** Insert 30.

30 is smaller than 50, so go left.

```text
   50
  /
 30
```

**Step 3\:** Insert 70.

70 is greater than 50, so go right.

```text
   50
  /  \
 30   70
```

**Step 4\:** Insert 20.

- 20 is smaller than 50.
- Move left to 30.
- 20 is smaller than 30.
- Insert on the left.

```text
      50
     /  \
    30   70
   /
  20
```

The recursive insertion function does exactly this.

```cpp
if (node == NULL)
    return new Node(value);
```

This is the base case. We found an empty position.

```cpp
if (value < node->data)
    node->left = insert(node->left, value);
```

If the value is smaller, recursively insert into the left subtree.

Notice why we assign the result\:

```cpp
node->left = insert(node->left, value);
```

The recursive call may create a new node, and we need to connect it to its parent.

The same logic applies to the right subtree.

## 2.4 BST searching

Suppose we search for 40.

```text
          50
         /
        30
          \
           40
```

Search process\:

1. Compare 40 with 50.
2. 40 is smaller, move left.
3. Compare 40 with 30.
4. 40 is greater, move right.
5. Found\!

Code\:

```cpp
bool search(Node* node, int value) {
    if (node == NULL)
        return false;

    if (node->data == value)
        return true;

    if (value < node->data)
        return search(node->left, value);

    return search(node->right, value);
}
```

Remember\:

- Smaller → Left
- Greater → Right
- Equal → Found

## 2.5 Tree traversals

There are three major depth-first traversals.

Consider\:

```text
        1
       / \
      2   3
     / \
    4   5
```

**1\. Inorder (Left, Root, Right)**

```cpp
inorder(node->left);
cout << node->data;
inorder(node->right);
```

Output\:

```text
4 2 5 1 3
```

Important: Inorder traversal of a BST produces values in ascending order.

**2\. Preorder (Root, Left, Right)**

```cpp
cout << node->data;
preorder(node->left);
preorder(node->right);
```

Output\:

```text
1 2 4 5 3
```

**3\. Postorder (Left, Right, Root)**

```cpp
postorder(node->left);
postorder(node->right);
cout << node->data;
```

Output\:

```text
4 5 2 3 1
```

Memorize\:

| Traversal | Order |
| --------- | ----- |
| Inorder   | LNR   |
| Preorder  | NLR   |
| Postorder | LRN   |

N = Node (root).

## 2.6 BST deletion

(Frequently tested implementation)

Deletion is one of the most important BST operations.

There are three cases.

**Case 1: Deleting a leaf node**

```text
       50
      /  \
     30   70
```

Delete 30.

Simply remove it.

```text
       50
         \
          70
```

**Case 2: Node has one child**

```text
       50
      /
     30
       \
        40
```

Delete 30.

Connect its parent directly to 40.

```text
       50
      /
     40
```

**Case 3: Node has two children**

```text
         50
        /  \
       30   70
      / \   / \
     20 40 60 80
```

Delete 50.

We cannot simply remove it because it has two children.

Instead\:

1. Find its inorder successor (smallest value in the right subtree).
2. Copy that value into the node.
3. Delete the successor from its original position.

The inorder successor here is 60.

Result\:

```text
         60
        /  \
       30   70
      / \     \
     20 40     80
```

Why 60?

Because it is the smallest value greater than 50.

You can alternatively use the inorder predecessor (largest value in the left subtree).

### BST deletion implementation

```cpp
Node* findMin(Node* node) {
    while (node->left != NULL)
        node = node->left;

    return node;
}

Node* deleteNode(Node* node, int value) {
    if (node == NULL)
        return NULL;

    if (value < node->data)
        node->left = deleteNode(node->left, value);

    else if (value > node->data)
        node->right = deleteNode(node->right, value);

    else {
        // Case 1 and 2
        if (node->left == NULL) {
            Node* temp = node->right;
            delete node;
            return temp;
        }

        if (node->right == NULL) {
            Node* temp = node->left;
            delete node;
            return temp;
        }

        // Case 3: Two children
        Node* temp = findMin(node->right);

        node->data = temp->data;

        node->right = deleteNode(node->right, temp->data);
    }

    return node;
}
```

The three cases are worth understanding thoroughly.

**Why do we return `temp` when deleting a node with one child?**

Because the parent must connect directly to the deleted node's child.

For example\:

```text
Parent -> Deleted Node -> Child
```

After deletion\:

```text
Parent -> Child
```

The returned pointer updates the parent's connection.

**Why do we return `node` at the end?**

Because the tree's root pointer may have changed during deletion. Returning the updated node allows the parent to reconnect correctly.

Remember to add a public wrapper\:

```cpp
void deleteValue(int value) {
    root = deleteNode(root, value);
}
```

---

# 3\. AVL Trees

(Very important)

AVL is a self-balancing Binary Search Tree.

A normal BST can become unbalanced.

For example, insert\:

```text
10, 20, 30, 40, 50
```

A normal BST becomes\:

```text
10
  \
   20
     \
      30
        \
         40
           \
            50
```

This is practically a linked list\!

Searching becomes inefficient.

AVL solves this problem by automatically balancing the tree after insertion and deletion.

## 3.1 Balance Factor

Balance Factor (BF) tells us whether a node is balanced.

$$
BF = Height(Left) - Height(Right)
$$

An AVL node is balanced if\:

$$
BF \in \{-1,0,+1\}
$$

| Balance Factor | Meaning                         |
| -------------- | ------------------------------- |
| \+1            | Left subtree is taller by 1     |
| 0              | Both subtrees have equal height |
| \-1            | Right subtree is taller by 1    |
| \+2            | Left-heavy; unbalanced          |
| \-2            | Right-heavy; unbalanced         |

For example\:

```text
       30
      /  \
     20   40
```

Both children are leaves.

```text
BF(30) = 1 - 1 = 0
```

Balanced\!

## 3.2 Four AVL rotations

(Must memorize all four)

There are four possible imbalance cases.

### Case 1: LL (Left-Left)

Insertion happens in the left subtree of the left child.

Example\:

```text
       30
      /
     20
    /
   10
```

Solution: Right rotation.

```text
       20
      /  \
     10   30
```

### Case 2: RR (Right-Right)

Insertion happens in the right subtree of the right child.

```text
   10
     \
      20
        \
         30
```

Solution: Left rotation.

```text
       20
      /  \
     10   30
```

### Case 3: LR (Left-Right)

Insertion happens in the right subtree of the left child.

```text
       30
      /
     10
       \
        20
```

Solution\:

1. Left rotate the left child.
2. Right rotate the unbalanced node.

Result\:

```text
       20
      /  \
     10   30
```

### Case 4: RL (Right-Left)

Insertion happens in the left subtree of the right child.

```text
   10
     \
      30
     /
    20
```

Solution\:

1. Right rotate the right child.
2. Left rotate the unbalanced node.

Result\:

```text
       20
      /  \
     10   30
```

### Memorization trick

| Case | Rotation         |
| ---- | ---------------- |
| LL   | Right            |
| RR   | Left             |
| LR   | Left, then Right |
| RL   | Right, then Left |

The first letter indicates the heavy side; the second indicates the direction of the insertion.

## 3.3 AVL implementation

You should understand these functions because most AVL implementations are built from them\:

1. `getHeight()`
2. `getBalance()`
3. `rightRotate()`
4. `leftRotate()`
5. `insert()`

Let's implement them.

```cpp
#include <iostream>
using namespace std;

class AVL {
    class Node {
    public:
        int data;
        int height;
        Node* left;
        Node* right;

        Node(int value) {
            data = value;
            height = 1;
            left = NULL;
            right = NULL;
        }
    };

    Node* root;

    int getHeight(Node* node) {
        if (node == NULL)
            return 0;

        return node->height;
    }

    int getBalance(Node* node) {
        if (node == NULL)
            return 0;

        return getHeight(node->left) -
               getHeight(node->right);
    }

    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = 1 + max(getHeight(y->left),
                            getHeight(y->right));

        x->height = 1 + max(getHeight(x->left),
                            getHeight(x->right));

        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = 1 + max(getHeight(x->left),
                            getHeight(x->right));

        y->height = 1 + max(getHeight(y->left),
                            getHeight(y->right));

        return y;
    }

    Node* insert(Node* node, int value) {
        if (node == NULL)
            return new Node(value);

        if (value < node->data)
            node->left = insert(node->left, value);

        else if (value > node->data)
            node->right = insert(node->right, value);

        else
            return node;

        node->height = 1 + max(getHeight(node->left),
                               getHeight(node->right));

        int balance = getBalance(node);

        // LL
        if (balance > 1 && value < node->left->data)
            return rightRotate(node);

        // RR
        if (balance < -1 && value > node->right->data)
            return leftRotate(node);

        // LR
        if (balance > 1 && value > node->left->data) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // RL
        if (balance < -1 && value < node->right->data) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

public:
    AVL() {
        root = NULL;
    }

    void insert(int value) {
        root = insert(root, value);
    }
};
```

### Understand the height update

```cpp
node->height = 1 + max(getHeight(node->left),
                       getHeight(node->right));
```

Height of a node is\:

$$
1 + \max(LeftHeight,RightHeight)
$$

A NULL node has height 0.

A leaf has height 1.

### Understand the rotation conditions

```cpp
if (balance > 1 && value < node->left->data)
```

This means\:

- Balance is +2 or greater.
- Left subtree is too tall.
- New value was inserted into the left child's left side.

Therefore LL.

Similarly\:

```cpp
if (balance < -1 && value > node->right->data)
```

This is RR.

**Exam warning\:** AVL deletion is more complicated than insertion. If deletion was taught, revise it too. After deleting a node, update heights and rebalance using the balance factors of the affected subtrees. Don't assume insertion rotations alone are sufficient.

## 3.4 BST vs AVL

| Feature        | BST                      | AVL        |
| -------------- | ------------------------ | ---------- |
| Balancing      | Not automatic            | Automatic  |
| Balance factor | No requirement           | \-1, 0, +1 |
| Rotations      | No                       | Yes        |
| Searching      | Average $O(\log n)$, worst $O(n)$   | $O(\log n)$        |
| Insertion      | Average $O(\log n)$, worst $O(n)$   | $O(\log n)$        |
| Deletion       | Average $O(\log n)$, worst $O(n)$ | $O(\log n)$       |

---

# 4\. Graphs

(Very important)

A graph is a non-linear data structure consisting of\:

- Vertices (nodes)
- Edges (connections)

For example, a university campus navigation system\:

- Buildings are vertices.
- Roads connecting buildings are edges.

## 4.1 Types of graphs

**Undirected graph**

Edges have no direction.

```text
A ----- B
|       |
|       |
C ----- D
```

If A is connected to B, B is also connected to A.

**Directed graph**

Edges have directions.

```text
A ----> B
|
v
C
```

A can reach B, but B cannot necessarily reach A.

**Weighted graph**

Edges have weights/costs.

```text
A ----5---- B
 \         /
  3       2
   \     /
     C
```

Weights could represent distance, time or cost.

**Unweighted graph**

Edges simply indicate connections without weights.

## 4.2 Graph representations

There are two major ways to represent graphs.

### A. Adjacency Matrix

A 2D array.

Consider\:

```text
A ----- B
|
|
C
```

Matrix\:

|   | A | B | C |
| - | - | - | - |
| A | 0 | 1 | 1 |
| B | 1 | 0 | 0 |
| C | 1 | 0 | 0 |

Code\:

```cpp
int graph[5][5] = {0};

graph[0][1] = 1;
graph[1][0] = 1;

graph[0][2] = 1;
graph[2][0] = 1;
```

For an undirected graph, we update both directions.

For a directed graph, we only update the specified direction.

For a weighted graph\:

```cpp
graph[0][1] = 5;
graph[1][0] = 5;
```

Use a special value such as 0 or -1 to represent no edge, depending on your implementation.

**Important\:** An adjacency matrix is not restricted to unweighted graphs. It can represent both weighted and unweighted graphs.

### B. Adjacency List

Each vertex maintains a list of its neighbors.

```text
A -> B -> C
B -> A
C -> A
```

A simple implementation using arrays\:

```cpp
int adj[5][5];
int degree[5] = {0};

void addEdge(int u, int v) {
    adj[u][degree[u]++] = v;
    adj[v][degree[v]++] = u;
}
```

Here, `degree[u]` tells us how many neighbors vertex `u` has.

This is an undirected graph implementation.

### Matrix vs List

| Feature         | Adjacency Matrix | Adjacency List |
| --------------- | ---------------- | -------------- |
| Storage         | $O(V^2)$             | $O(V+E)$           |
| Check edge      | $O(1)$             | $O(degree)$           |
| Find neighbors  | $O(V)$             | $O(degree)$           |
| Best suited for | Dense graphs     | Sparse graphs  |

---

## 4.3 BFS - Breadth First Search

(Must know implementation)

BFS explores a graph level by level.

It uses a **Queue**\.

Imagine searching for people in a social network\:

1. Visit your immediate friends.
2. Visit friends of those friends.
3. Continue level by level.

### BFS implementation using adjacency matrix

```cpp
#include <iostream>
using namespace std;

#define MAX 10

class Graph {
    int adj[MAX][MAX];
    bool visited[MAX];
    int vertices;

public:
    Graph(int v) {
        vertices = v;

        for (int i = 0; i < MAX; i++) {
            visited[i] = false;

            for (int j = 0; j < MAX; j++)
                adj[i][j] = 0;
        }
    }

    void addEdge(int u, int v) {
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    void BFS(int start) {
        int queue[MAX];
        int front = 0, rear = 0;

        visited[start] = true;
        queue[rear++] = start;

        while (front < rear) {
            int current = queue[front++];

            cout << current << " ";

            for (int i = 0; i < vertices; i++) {
                if (adj[current][i] == 1 &&
                    !visited[i]) {

                    visited[i] = true;
                    queue[rear++] = i;
                }
            }
        }
    }
};

int main() {
    Graph g(5);

    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 4);

    g.BFS(0);
}
```

### Understand the queue

```cpp
int queue[MAX];
int front = 0, rear = 0;
```

- `front` identifies the next element to remove.
- `rear` identifies where to insert the next element.

```cpp
queue[rear++] = start;
```

Enqueue.

```cpp
int current = queue[front++];
```

Dequeue.

```cpp
visited[start] = true;
```

We mark a node visited when adding it to the queue, not when removing it. This prevents duplicate insertion.

### BFS dry run

Graph\:

```text
       0
      / \
     1   2
     |   |
     3   4
```

Starting from 0\:

| Step | Queue | Visited       |
| ---- | ----- | ------------- |
| 1    | 0     | 0             |
| 2    | 1, 2  | 0, 1, 2       |
| 3    | 2, 3  | 0, 1, 2, 3    |
| 4    | 3, 4  | 0, 1, 2, 3, 4 |
| 5    | 4     | All           |
| 6    | Empty | All           |

Output\:

```text
0 1 2 3 4
```

BFS finds shortest paths in terms of number of edges in an unweighted graph.

---

## 4.4 DFS - Depth First Search

DFS explores as far as possible along one path before backtracking.

It uses\:

- Recursion (implicit call stack), or
- An explicit stack.

### DFS implementation using recursion

```cpp
#include <iostream>
using namespace std;

#define MAX 10

class Graph {
    int adj[MAX][MAX];
    bool visited[MAX];
    int vertices;

    void DFSRecursion(int current) {
        visited[current] = true;

        cout << current << " ";

        for (int i = 0; i < vertices; i++) {
            if (adj[current][i] == 1 &&
                !visited[i]) {

                DFSRecursion(i);
            }
        }
    }

public:
    Graph(int v) {
        vertices = v;

        for (int i = 0; i < MAX; i++) {
            visited[i] = false;

            for (int j = 0; j < MAX; j++)
                adj[i][j] = 0;
        }
    }

    void addEdge(int u, int v) {
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    void DFS(int start) {
        DFSRecursion(start);
    }
};

int main() {
    Graph g(5);

    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 4);

    g.DFS(0);
}
```

### Understand the recursive function

```cpp
visited[current] = true;
```

Mark the current vertex visited.

```cpp
cout << current << " ";
```

Process it.

```cpp
for (int i = 0; i < vertices; i++)
```

Check every possible neighbor.

```cpp
if (adj[current][i] == 1 && !visited[i])
```

Only move to a connected, unvisited vertex.

```cpp
DFSRecursion(i);
```

Go deeper.

When no unvisited neighbor remains, recursion returns to the previous node. That is backtracking.

### BFS vs DFS

| BFS                                | DFS                              |
| ---------------------------------- | -------------------------------- |
| Queue                              | Stack / Recursion                |
| Level by level                     | Goes deep first                  |
| Shortest path in unweighted graphs | Does not guarantee shortest path |
| Iterative normally                 | Recursive or iterative           |

---

# 5\. Important Graph Algorithms

Your previous DSA practice included Dijkstra, Prim and Kruskal, so I would definitely revise them.

## 5.1 Dijkstra's Algorithm

Used to find the shortest distance from one starting vertex to all other vertices in a weighted graph with non-negative edge weights.

Example\:

```text
       4
   A ------ B
   |        |
  2|        |1
   |        |
   C ------ D
       3
```

Suppose we start at A.

Possible paths\:

- A → B = 4
- A → C = 2
- A → C → D = 5
- A → C → D → B = 6

The shortest distance to D is 5.

### Main idea

1. Initialize all distances as infinity.
2. Set starting vertex distance to 0.
3. Select the unvisited vertex with minimum distance.
4. Update distances of its neighbors.
5. Mark it visited.
6. Repeat.

The important formula is\:

$$
newDistance = dist[u] + weight(u,v)
$$

If\:

$$
newDistance < dist[v]
$$

Then update\:

$$
dist[v] = newDistance
$$

**Important\:** Dijkstra is not suitable for graphs with negative edge weights.

## 5.2 Prim's Algorithm

Prim finds a Minimum Spanning Tree (MST).

An MST connects all vertices with the minimum possible total edge weight, without cycles.

Its approach\:

1. Start with any vertex.
2. Select the minimum-weight edge connecting the visited set to an unvisited vertex.
3. Add that vertex.
4. Repeat until all vertices are connected.

## 5.3 Kruskal's Algorithm

Kruskal also finds an MST, but works differently.

1. Sort all edges by weight.
2. Select the smallest edge.
3. Check whether adding it creates a cycle.
4. If no cycle, include it.
5. Continue until $V-1$ edges are selected.

### Prim vs Kruskal vs Dijkstra

| Algorithm | Purpose                        | Main technique        |
| --------- | ------------------------------ | --------------------- |
| BFS       | Graph traversal                | Queue                 |
| DFS       | Graph traversal                | Recursion / Stack     |
| Dijkstra  | Shortest paths from one source | Greedy                |
| Prim      | Minimum spanning tree          | Greedy                |
| Kruskal   | Minimum spanning tree          | Greedy + Disjoint Set |

### Disjoint Set / Union-Find

Kruskal needs a way to check whether two vertices already belong to the same connected component.

```cpp
int findParent(int parent[], int v) {
    while (parent[v] != v)
        v = parent[v];

    return v;
}
```

Initially\:

```cpp
for (int i = 0; i < n; i++)
    parent[i] = i;
```

Each vertex initially belongs to its own set.

To join two sets\:

```cpp
int pu = findParent(parent, u);
int pv = findParent(parent, v);

if (pu != pv) {
    parent[pu] = pv;
}
```

If `pu == pv`, adding that edge would create a cycle.

This is the same basic technique used in your previous Kruskal practice.

---

# 6\. Backtracking

(Very important)

This is particularly relevant to Practice Tasks 2 and 3.

Backtracking is an algorithmic technique in which we\:

1. Make a choice.
2. Explore the consequences.
3. Check whether the choice is valid.
4. If it fails, undo the choice.
5. Try another possibility.

Think of solving a maze.

You take a path. If it leads to a dead end, you return to the previous intersection and choose another path.

## 6.1 The basic backtracking structure

Memorize this pattern\:

```cpp
void solve(int index) {

    if (baseCase) {
        // Solution found
        return;
    }

    for (int i = 0; i < choices; i++) {

        if (isValid(i)) {

            // Make choice

            solve(index + 1);

            // Undo choice
        }
    }
}
```

Three things are essential\:

- Choose
- Recurse
- Undo

The undo operation is called *backtracking*\.

## 6.2 Example: Generate permutations

Suppose we have\:

```text
1, 2, 3
```

We want all possible arrangements.

Output\:

```text
123
132
213
231
312
321
```

Code\:

```cpp
#include <iostream>
using namespace std;

int arr[3] = {1, 2, 3};
bool used[3] = {false};
int result[3];

void generate(int index) {

    if (index == 3) {
        for (int i = 0; i < 3; i++)
            cout << result[i];

        cout << endl;
        return;
    }

    for (int i = 0; i < 3; i++) {

        if (!used[i]) {

            result[index] = arr[i];
            used[i] = true;

            generate(index + 1);

            used[i] = false;
        }
    }
}

int main() {
    generate(0);
}
```

### Understand the logic

```cpp
if (index == 3)
```

We have filled all three positions. A complete permutation is ready.

```cpp
if (!used[i])
```

We cannot reuse an element.

```cpp
result[index] = arr[i];
```

Choose an element.

```cpp
used[i] = true;
```

Mark it as used.

```cpp
generate(index + 1);
```

Move to the next position.

```cpp
used[i] = false;
```

Undo the choice so that the same element can be used in another permutation.

**This last line is extremely important.** Without it, you won't generate all possible permutations.

## 6.3 Practice Task 3 - Security access codes

Your PDF says\:

- Five distinct digits.
- First digit cannot be zero.
- Sum must equal a target.
- Certain combinations are prohibited.
- Display a valid code or report failure.

This is a backtracking problem.

Let's identify the conditions.

```cpp
if (index == 5)
```

Five positions have been filled.

Then check\:

```cpp
if (sum == target)
```

If the sum matches, we found a valid code.

For the first digit\:

```cpp
if (index == 0 && digit == 0)
    continue;
```

For distinct digits\:

```cpp
if (used[digit])
    continue;
```

For the sum\:

```cpp
if (sum + digit > target)
    continue;
```

This is called pruning. We avoid exploring a branch that cannot produce the required sum.

### Complete implementation

```cpp
#include <iostream>
using namespace std;

int code[5];
bool used[10] = {false};
int target;
bool found = false;

bool validCombination(int index) {
    // Add forbidden combination conditions here
    return true;
}

void generate(int index, int sum) {

    if (index == 5) {
        if (sum == target && validCombination(index)) {
            for (int i = 0; i < 5; i++)
                cout << code[i];

            cout << endl;
            found = true;
        }

        return;
    }

    for (int digit = 0; digit <= 9; digit++) {

        if (used[digit])
            continue;

        if (index == 0 && digit == 0)
            continue;

        if (sum + digit > target)
            continue;

        code[index] = digit;
        used[digit] = true;

        generate(index + 1, sum + digit);

        used[digit] = false;
    }
}

int main() {
    cout << "Enter target sum: ";
    cin >> target;

    generate(0, 0);

    if (!found)
        cout << "No valid code found";
}
```

This prints all codes satisfying the implemented conditions. To print only the first valid code, return a success value from the recursive function and stop exploring once one is found.

The forbidden combinations are not specified in your PDF, so their exact implementation depends on the actual restrictions provided in the exam.

## 6.4 Practice Task 2 - Parking allocation

This is another constraint satisfaction problem.

Your PDF specifies\:

- Six parking slots.
- Three floors.
- Vehicles have different size categories and priorities.
- Same-category vehicles cannot occupy slots with the same number.
- Certain vehicles cannot share a floor.

Imagine\:

```text
Floor 1: Slots 1, 2
Floor 2: Slots 1, 2
Floor 3: Slots 1, 2
```

For every vehicle\:

1. Try an available floor.
2. Try an available slot.
3. Check vehicle size compatibility.
4. Check same-category slot-number restriction.
5. Check floor restrictions.
6. If valid, assign the vehicle.
7. Move to the next vehicle.
8. If a later vehicle cannot be assigned, undo the previous assignment.

Pseudocode\:

```cpp
bool solve(int vehicle) {

    if (vehicle == totalVehicles)
        return true;

    for (int floor = 0; floor < 3; floor++) {

        for (int slot = 0; slot < 2; slot++) {

            if (isValid(vehicle, floor, slot)) {

                assign(vehicle, floor, slot);

                if (solve(vehicle + 1))
                    return true;

                removeAssignment(vehicle);
            }
        }
    }

    return false;
}
```

### The most important thing to understand

`isValid()` is the brain of this problem.

It must verify all restrictions before making an assignment.

For example\:

```cpp
bool isValid(int vehicle, int floor, int slot) {
    // Slot must be empty
    // Vehicle size must fit
    // Same category cannot use same slot number
    // Restricted vehicles cannot share a floor

    return true;
}
```

The actual conditions depend on the input provided in the question.

## 6.5 Backtracking vs Recursion

This is a common conceptual question.

| Recursion                                 | Backtracking                               |
| ----------------------------------------- | ------------------------------------------ |
| Function calls itself                     | Uses recursion to explore choices          |
| Doesn't necessarily undo choices          | Usually undoes choices                     |
| Can solve factorial, tree traversal, etc. | Solves constraint and combination problems |

Every recursive backtracking solution uses recursion, but not every recursive solution is backtracking.

---

# 7\. Hashing

(Very important)

Hashing is a technique used to store and retrieve data efficiently using a key.

Imagine a university storing student records using roll numbers.

Instead of searching every record one by one, we calculate where a record should be stored.

This is done using a hash function.

## 7.1 Hash function

A simple hash function\:

$$
index = key \bmod tableSize
$$

Suppose\:

```text
Table size = 10
Key = 25
```

Then\:

$$
25 \bmod 10 = 5
$$

So we store the key at index 5.

Another example\:

| Key | Hash function | Index |
| --- | ------------- | ----- |
| 25  | 25 % 10       | 5     |
| 32  | 32 % 10       | 2     |
| 47  | 47 % 10       | 7     |
| 18  | 18 % 10       | 8     |

## 7.2 Collision

A collision occurs when two different keys produce the same index.

Example\:

```text
25 % 10 = 5
35 % 10 = 5
45 % 10 = 5
```

All three keys want index 5.

How do we handle this?

There are several techniques.

## 7.3 Collision resolution techniques

### A. Linear Probing

If the calculated index is occupied, check the next index.

Formula\:

$$
index = (h(key)+i)\bmod tableSize
$$

Example\:

Insert 25, 35 and 45 into a table of size 10.

```text
25 % 10 = 5
```

Index 5 is empty.

```text
35 % 10 = 5
```

Index 5 is occupied, so check 6.

```text
45 % 10 = 5
```

Index 5 occupied, 6 occupied, so use 7.

Result\:

```text
Index:  0 1 2 3 4 5  6  7  8 9
Value:  - - - - - 25 35 45 - -
```

### B. Quadratic Probing

Instead of checking the next position, we use squares.

Formula\:

$$
index=(h(key)+i^2)\bmod tableSize
$$

If the original position is occupied, check\:

- $h+1^2$
- $h+2^2$
- $h+3^2$

And so on.

### C. Chaining

Each index stores a linked list of elements.

Example\:

```text
Index 0 -> NULL
Index 1 -> NULL
Index 2 -> NULL
Index 3 -> NULL
Index 4 -> NULL
Index 5 -> 25 -> 35 -> 45 -> NULL
```

All keys with the same hash index are stored in a linked list.

### Comparison

| Technique         | How it handles collision              |
| ----------------- | ------------------------------------- |
| Linear probing    | Checks next position                  |
| Quadratic probing | Checks squared offsets                |
| Chaining          | Stores multiple values in linked list |

## 7.4 Hashing implementation using linear probing

Let's implement insertion and searching.

```cpp
#include <iostream>
using namespace std;

#define SIZE 10

class HashTable {
    int table[SIZE];

    int hashFunction(int key) {
        return key % SIZE;
    }

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++)
            table[i] = -1;
    }

    void insert(int key) {
        int index = hashFunction(key);

        for (int i = 0; i < SIZE; i++) {

            int pos = (index + i) % SIZE;

            if (table[pos] == -1) {
                table[pos] = key;
                return;
            }

            if (table[pos] == key) {
                cout << "Duplicate key\n";
                return;
            }
        }

        cout << "Hash table is full\n";
    }

    bool search(int key) {
        int index = hashFunction(key);

        for (int i = 0; i < SIZE; i++) {

            int pos = (index + i) % SIZE;

            if (table[pos] == -1)
                return false;

            if (table[pos] == key)
                return true;
        }

        return false;
    }

    void display() {
        for (int i = 0; i < SIZE; i++)
            cout << i << " : " << table[i] << endl;
    }
};

int main() {
    HashTable h;

    h.insert(25);
    h.insert(35);
    h.insert(45);

    h.display();

    cout << h.search(35);
}
```

### Understand these important lines

```cpp
int index = hashFunction(key);
```

Calculate the original index.

```cpp
int pos = (index + i) % SIZE;
```

Find the next available position using linear probing.

```cpp
if (table[pos] == -1)
```

An empty position is found.

```cpp
if (table[pos] == key)
```

Avoid inserting a duplicate key.

### Important: Hash table deletion

Deletion is slightly tricky.

Suppose\:

```text
Index 5 -> 25
Index 6 -> 35
Index 7 -> 45
```

We delete 35.

If we simply set index 6 to `-1`, searching for 45 will stop at index 6 and incorrectly report that 45 doesn't exist.

The solution is a special marker called a tombstone.

Use three states\:

- `-1`\: Never occupied.
- `-2`\: Deleted.
- Other value: Occupied.

When searching, continue past `-2`, but stop at `-1`\.

When inserting, deleted positions can be reused.

This is a very important implementation detail.

## 7.5 Hashing complexity

| Operation | Average | Worst |
| --------- | ------- | ----- |
| Insert    | $O(1)$    | $O(n)$  |
| Search    | $O(1)$    | $O(n)$  |
| Delete    | $O(1)$    | $O(n)$  |

Hashing is especially useful when you need fast lookup using unique IDs.

### Applying hashing to your practice PDF

**Task 5: Delivery agents**

Possible hash key\:

```text
Agent ID
```

Operations\:

- Insert new agent.
- Reject duplicate ID.
- Search an agent.
- Update completed deliveries.
- Calculate average deliveries.
- Filter agents based on performance.
- Find top-performing agents.

**Task 6: Cinema reservations**

Possible hash key\:

```text
Booking number
```

Operations\:

- Insert a reservation.
- Reject duplicate booking numbers.
- Search and modify a reservation.
- Delete cancelled reservations.
- Check seat availability.
- Count occupied seats.
- Identify the show with the most reservations.

One distinction: hashing can locate a booking by its booking number, but it does not automatically tell you whether a seat is occupied. You must maintain and check seat availability separately.

---

# 8\. Sorting Algorithms

Your practice Task 4 involves inserting student records in a required order and displaying records according to performance. Sorting is therefore worth revising.

Sorting means arranging data in a particular order.

For example\:

```text
Before:  50 20 40 10 30
After:   10 20 30 40 50
```

## 8.1 Bubble Sort

Repeatedly compares adjacent elements and swaps them if they are in the wrong order.

```cpp
void bubbleSort(int arr[], int n) {

    for (int i = 0; i < n - 1; i++) {

        for (int j = 0; j < n - i - 1; j++) {

            if (arr[j] > arr[j + 1]) {

                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}
```

Example\:

```text
5 3 4 1
```

First pass\:

```text
3 5 4 1
3 4 5 1
3 4 1 5
```

Largest element reaches the end.

## 8.2 Selection Sort

Find the smallest element and place it at the beginning of the unsorted portion.

```cpp
void selectionSort(int arr[], int n) {

    for (int i = 0; i < n - 1; i++) {

        int minIndex = i;

        for (int j = i + 1; j < n; j++) {

            if (arr[j] < arr[minIndex])
                minIndex = j;
        }

        int temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }
}
```

## 8.3 Insertion Sort

Builds a sorted portion one element at a time.

```cpp
void insertionSort(int arr[], int n) {

    for (int i = 1; i < n; i++) {

        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {

            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}
```

## 8.4 Merge Sort

Merge Sort uses divide and conquer.

1. Divide the array into halves.
2. Recursively sort each half.
3. Merge the sorted halves.

Complexity\:

$$
O(n\log n)
$$

## 8.5 Quick Sort

Quick Sort also uses divide and conquer.

1. Choose a pivot.
2. Partition the array around the pivot.
3. Recursively sort the left and right partitions.

Average complexity\:

$$
O(n\log n)
$$

Worst case\:

$$
O(n^2)
$$

### Sorting comparison

| Algorithm | Best   | Average | Worst |
| --------- | ------ | ------- | ----- |
| Bubble    | $O(n)$\* | $O(n^2)$    | $O(n^2)$  |
| Selection | $O(n^2)$   | $O(n^2)$    | $O(n^2)$  |
| Insertion | $O(n)$   | $O(n^2)$    | $O(n^2)$  |
| Merge     | $O(n\log n)$   | $O(n\log n)$    | $O(n\log n)$  |
| Quick     | $O(n\log n)$   | $O(n\log n)$    | $O(n^2)$  |

\*Bubble Sort best case assumes an optimized implementation with a swap flag.

**Task 4 application\:** You may need to sort students by obtained marks, calculate department-wise performance, filter students requiring re-evaluation, and update marks after corrections.

If the question says to display top-performing students without modifying the original records, you can copy the records into a temporary array and sort that copy.

---

# 9\. Complexity Analysis - Big O

You should know this because teachers often ask you to compare algorithms.

Big O describes how the time or space required by an algorithm grows as input size increases.

| Complexity | Name         | Example                      |
| ---------- | ------------ | ---------------------------- |
| $O(1)$       | Constant     | Array access                 |
| $O(\log n)$       | Logarithmic  | Binary search                |
| $O(n)$       | Linear       | Linear search                |
| $O(n\log n)$       | Linearithmic | Merge Sort                   |
| $O(n^2)$       | Quadratic    | Bubble Sort                  |
| $O(2^n)$       | Exponential  | Some backtracking algorithms |
| $O(n!)$       | Factorial    | Generating permutations      |

Some important complexities\:

| Structure / Algorithm | Average or typical complexity |
| --------------------- | ----------------------------- |
| BST search            | $O(\log n)$ average                  |
| AVL search            | $O(\log n)$                          |
| BFS                   | $O(V+E)$ with adjacency list      |
| DFS                   | $O(V+E)$ with adjacency list      |
| Dijkstra              | Depends on implementation     |
| Hashing search        | $O(1)$ average                  |
| Merge Sort            | $O(n\log n)$                          |
| Permutations          | $O(n!)$ outputs                  |

For adjacency matrix BFS/DFS, complexity is $O(V^2)$\.

---

# 10\. How to approach all six practice tasks

Now let's connect everything to the actual PDF your teacher provided.

This is arguably the most important section because the exam may give you a new scenario with similar requirements but different names and values.

## Task 1 - Museum artifacts

Your records contain\:

```text
Artifact Number
Discovery Year
Category
Estimated Value
```

Requirements\:

| Requirement                                 | What you need to implement                            |
| ------------------------------------------- | ----------------------------------------------------- |
| Organize using artifact numbers             | Insert records in a chosen structure, potentially BST |
| Find artifacts by year and value            | Searching and filtering                               |
| Remove selected categories                  | Conditional deletion                                  |
| Accept new artifacts using updated criteria | Validate before insertion                             |
| Display oldest and most valuable            | Minimum/maximum search                                |

A BST keyed by artifact number is one possible implementation.

For example\:

```text
             105
            /   \
          102    110
         /         \
       101          115
```

Each node stores the full artifact record, but the BST ordering uses only the artifact number.

You can search by artifact number efficiently. However, discovery year and estimated value are separate fields, so finding records based on those conditions may require traversing the entire tree.

For example\:

```cpp
if (node->year < 1900 && node->value > 100000)
    cout << node->artifactNumber;
```

This is a filtering condition, not a BST search condition.

**Important distinction\:** The BST ordering does not automatically organize artifacts by discovery year or estimated value.

## Task 2 - Parking allocation

(Backtracking)

You have six slots and three floors.

Each vehicle must be assigned a valid slot.

Your program needs to maintain an assignment array, for example\:

```cpp
int floorAssigned[10];
int slotAssigned[10];
```

For every vehicle, try available positions and check\:

1. Is the slot empty?
2. Does the vehicle fit?
3. Is another vehicle of the same category using the same slot number?
4. Are these two vehicles prohibited from sharing a floor?

If any condition fails, try another position.

If no position works, return to the previous vehicle and undo its assignment.

This is classic constraint-based backtracking.

## Task 3 - Security codes

(Backtracking)

Five distinct digits.

Conditions\:

```text
First digit != 0
All digits are distinct
Sum = target
Forbidden combinations are rejected
```

Your important variables\:

```cpp
int code[5];
bool used[10];
int target;
```

Your recursion variable\:

```cpp
index
```

Your base case\:

```cpp
if (index == 5)
```

Your choice\:

```cpp
code[index] = digit;
```

Your validation\:

```cpp
if (!used[digit] && ...)
```

Your recursive call\:

```cpp
generate(index + 1, sum + digit);
```

Your undo\:

```cpp
used[digit] = false;
```

If you understand the permutation example above, you understand the foundation of this question.

## Task 4 - Student results

Records\:

```text
Roll Number
Obtained Marks
Semester
Department
```

Possible operations\:

- Insert student records.
- Calculate department-wise average.
- Find students meeting re-evaluation conditions.
- Update corrected marks.
- Display students according to performance.
- Verify the required ordering.

### Department-wise average

Suppose\:

```text
CS: 80, 90, 70
AI: 85, 95
```

Then\:

$$
CS Average = \frac{80+90+70}{3}=80
$$

$$
AI Average = \frac{85+95}{2}=90
$$

You can maintain separate totals and counts for each department.

### Re-evaluation condition

Suppose the exam says\:

- Marks below 50.
- Semester must be 2.
- Department must be AI.

Then\:

```cpp
if (marks < 50 &&
    semester == 2 &&
    department == AI)
{
    // Add to re-evaluation list
}
```

The actual conditions will be given in the question.

### Important: Preserve original records

If the question asks you to display records according to performance without changing the original arrangement, make a copy before sorting.

```cpp
Student original[100];
Student temp[100];
```

Copy the records, sort `temp`, and display the result.

This preserves the original array.

## Task 5 - Delivery agents

(Hashing)

Records\:

```text
Agent ID
Assigned Area
Completed Deliveries
```

Use Agent ID as the hash key.

Operations\:

1. Register agent.
2. Reject duplicate IDs.
3. Calculate average deliveries.
4. Find agents above a given performance threshold.
5. Register new agents only if they meet the updated requirements.
6. Display top agents without modifying the original records.

Average\:

$$
Average = \frac{TotalDeliveries}{NumberOfAgents}
$$

To find top-performing agents, you can copy the records into another array and sort by deliveries in descending order.

Remember: hashing handles ID-based lookup. Sorting or scanning handles performance ranking.

## Task 6 - Cinema reservations

(Hashing)

Records\:

```text
Booking Number
Seat Number
Show Timing
```

Use booking number as the key.

Your operations\:

| Requirement             | Operation                    |
| ----------------------- | ---------------------------- |
| Register booking        | Hash insertion               |
| Reject repeated booking | Duplicate detection          |
| Modify seat and timing  | Search + update              |
| Cancel reservation      | Search + deletion            |
| Check seat availability | Search/availability tracking |
| Occupied percentage     | Counting                     |
| Most popular show       | Counting and maximum         |

Occupied percentage\:

$$
Occupied\% =
\frac{OccupiedSeats}{TotalSeats}\times100
$$

Suppose\:

```text
Total seats = 100
Occupied seats = 75
```

Then\:

$$
Occupied\% = 75\%
$$

To find the most popular show, count bookings for each show and maintain the maximum.

---

# 11\. Other concepts you must not forget

Your teacher explicitly says all concepts taught throughout the course are included. So don't prepare only the four highlighted topics.

Here are some foundational topics worth revising.

## 11.1 Stack

Stack follows LIFO\:

**Last In, First Out.**

Think of a stack of plates.

Main operations\:

- Push: Insert.
- Pop: Remove the top element.
- Peek: View top element.
- isEmpty: Check whether empty.

Array implementation\:

```cpp
int stack[100];
int top = -1;

void push(int value) {
    if (top == 99)
        return;

    stack[++top] = value;
}

void pop() {
    if (top == -1)
        return;

    top--;
}

int peek() {
    if (top == -1)
        return -1;

    return stack[top];
}
```

## 11.2 Queue

Queue follows FIFO\:

**First In, First Out.**

Think of a line of people.

Main operations\:

- Enqueue: Insert at rear.
- Dequeue: Remove from front.
- Front: View first element.
- isEmpty: Check whether empty.

This is especially important for BFS.

## 11.3 Linked Lists

A linked list consists of nodes connected using pointers.

A node contains\:

```cpp
class Node {
public:
    int data;
    Node* next;

    Node(int value) {
        data = value;
        next = NULL;
    }
};
```

Important operations\:

- Insertion at beginning.
- Insertion at end.
- Insertion at a specific position.
- Deletion at beginning.
- Deletion at end.
- Searching.
- Traversal.

Remember\:

```cpp
Node* temp = head;

while (temp != NULL) {
    cout << temp->data << " ";
    temp = temp->next;
}
```

Never lose the original `head` pointer when traversing.

## 11.4 Recursion

A recursive function calls itself.

Every recursive solution needs\:

1. Base case.
2. Recursive case.

Example: Factorial.

$$
n! = n \times (n-1)!
$$

```cpp
int factorial(int n) {
    if (n == 0)
        return 1;

    return n * factorial(n - 1);
}
```

Dry run\:

```text
factorial(4)
= 4 * factorial(3)
= 4 * 3 * factorial(2)
= 4 * 3 * 2 * factorial(1)
= 4 * 3 * 2 * 1 * factorial(0)
= 24
```

Recursion is fundamental to BST, AVL and backtracking.

---

# 12\. Important exam traps

These are things that can cost you marks even when you understand the algorithm.

| Mistake                                            | Correct approach                        |
| -------------------------------------------------- | --------------------------------------- |
| Forgetting to update the root after BST insertion  | `root = insert(root, value);`           |
| Forgetting to reconnect a child after BST deletion | Return the updated subtree pointer      |
| Confusing AVL LL and RR                            | LL = right rotation; RR = left rotation |
| Forgetting to update AVL heights                   | Update after insertion and rotation     |
| Using a queue for DFS                              | Use stack or recursion                  |
| Marking BFS vertices visited too late              | Mark when enqueuing                     |
| Forgetting to mark DFS vertices visited            | Mark before exploring neighbors         |
| Assuming matrix is only for unweighted graphs      | Matrices support weights too            |
| Forgetting the backtracking undo                   | Restore state after recursion           |
| Allowing zero as first access-code digit           | Explicitly reject it                    |
| Forgetting duplicate detection in hashing          | Check existing keys                     |
| Treating deleted hash slots as empty               | Use tombstones with open addressing     |
| Sorting original records when prohibited           | Sort a copy                             |

---

# 13\. Your final revision checklist

This is what I recommend you prioritize tonight.

**DSA final preparation tracker** (/ completed)

[Reset checklist]

# 14\. How I would spend your remaining preparation time

Since your paper is tomorrow, don't spend all your time reading theory. You need to write code.

| Priority | Topic                        | Suggested time |
| -------- | ---------------------------- | -------------- |
| 1        | BST + AVL                    | 1.5 hours      |
| 2        | Graphs + BFS/DFS             | 1.5 hours      |
| 3        | Backtracking                 | 1 hour         |
| 4        | Hashing                      | 1 hour         |
| 5        | Sorting + remaining concepts | 45 minutes     |
| 6        | Practice scenarios           | 1 hour         |

These are suggested study blocks, not mandatory timings.

## 15\. What I want you to be able to implement without help

Before entering the lab, you should be able to write these from a blank editor\:

1. BST with insertion, searching, traversal and deletion.
2. AVL with all four rotations.
3. Graph using an adjacency matrix.
4. BFS using an array-based queue.
5. DFS using recursion.
6. Dijkstra's algorithm.
7. Kruskal's algorithm using parent arrays.
8. Backtracking permutations.
9. Backtracking with multiple conditions.
10. Hash table using linear probing, including searching and deletion.

Also practice modifying these implementations to work with records instead of simple integers.

---

# 16\. Let's prepare for the actual exam

I don't want you to just read this guide and feel prepared. You need to prove that you can solve the questions independently.

My suggestion is to conduct a mock lab final using the exact style of your teacher's practice PDF.

## DSA Mock Final Exam

(Practice mode) (C++) (Implementation-based)

**Five sections\:**

1. BST and AVL - implement and debug.
2. Graphs - representations and algorithms.
3. Backtracking - solve a constraint problem.
4. Hashing - implement collision handling.
5. Integrated scenario - similar to your teacher's PDF.

I will give you one problem at a time. You write the code, and I will\:

- Check your logic.
- Identify implementation errors.
- Explain why something is incorrect.
- Give you hints before revealing the solution.
- Evaluate your answer like a lab examiner.

  ---

Difficulty

Basic - build confidence

Actual exam level - recommended

Challenging - tricky scenarios

Practice format

One question at a time

Full mock paper

[Start mock exam]

**My biggest advice\:** Give extra attention to AVL rotations, BST deletion, BFS/DFS, backtracking's undo operation, and hash-table collision handling. These are areas where understanding the concept is not enough; you must be able to implement them correctly.

You have already practised graphs, Dijkstra, Kruskal, AVL deletion and recursion with me. Don't restart those topics from zero. Focus on being able to reproduce the implementations independently.
