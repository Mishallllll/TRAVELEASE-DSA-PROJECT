// Unit 4 - Graphs (class notes converted to C++ using only structs, no STL)
// Vertices have user-entered labels (A, B, 10, Delhi, ...), not just 0..n-1.
#include <iostream>
#include <cstring>
using namespace std;

const int MAX_NODES = 50;
const int MAX_NAME  = 20;

/* ================= Queue struct (for BFS) ================= */
struct Queue {
    int data[MAX_NODES];
    int front, rear;            // empty when front > rear

    Queue() : front(0), rear(-1) {}
    bool isEmpty() const { return front > rear; }
    void insert(int v)  { data[++rear] = v; }
    int  remove()       { return data[front++]; }
};

/* ================= Vertex labels ================= */
struct Labels {
    int n;
    char names[MAX_NODES][MAX_NAME];

    Labels() : n(0) {}

    // returns index of a label, or -1 if it does not exist
    int indexOf(const char *s) const {
        for (int i = 0; i < n; ++i)
            if (strcmp(names[i], s) == 0) return i;
        return -1;
    }

    // read `count` unique vertex values from the user
    void read(int count) {
        n = 0;
        while (n < count) {
            cout << "Enter value of vertex " << n + 1 << ": ";
            char buf[MAX_NAME];
            cin.width(MAX_NAME);
            cin >> buf;
            if (indexOf(buf) != -1) {
                cout << "Vertex already exists, enter a different value.\n";
                continue;
            }
            strcpy(names[n++], buf);
        }
    }
};

// Ask for a vertex value, return its index (or -1 with a message)
int askVertex(const Labels &lb, const char *prompt) {
    char buf[MAX_NAME];
    cout << prompt;
    cin.width(MAX_NAME);
    cin >> buf;
    int idx = lb.indexOf(buf);
    if (idx == -1) cout << "Vertex not in graph.\n";
    return idx;
}

/* ================= Adjacency matrix ================= */
struct Graph {
    int n;                              // number of vertices
    Labels labels;                      // vertex values
    int adj[MAX_NODES][MAX_NODES];      // adjacency matrix
    bool undirected;

    Graph(int vertices = 0) : n(vertices), undirected(false) {
        for (int i = 0; i < MAX_NODES; ++i)
            for (int j = 0; j < MAX_NODES; ++j)
                adj[i][j] = 0;
    }

    // Edges are entered using vertex values; enter -1 -1 to stop
    void create() {
        char a[MAX_NAME], b[MAX_NAME];
        while (true) {
            cout << "Enter source and destination vertices (-1 -1 to stop): ";
            cin.width(MAX_NAME); cin >> a;
            cin.width(MAX_NAME); cin >> b;
            if (strcmp(a, "-1") == 0 || strcmp(b, "-1") == 0) break;
            int i = labels.indexOf(a), j = labels.indexOf(b);
            if (i == -1 || j == -1) {
                cout << "Vertex not in graph, edge ignored.\n";
                continue;
            }
            adj[i][j] = 1;
            if (undirected) adj[j][i] = 1;
        }
    }

    int indegree(int v) const {
        int count = 0;
        for (int i = 0; i < n; ++i)
            if (adj[i][v] == 1) ++count;
        return count;
    }

    int outdegree(int v) const {
        int count = 0;
        for (int j = 0; j < n; ++j)
            if (adj[v][j] == 1) ++count;
        return count;
    }

    void display() const {
        for (int i = 0; i < n; ++i) {
            cout << labels.names[i] << "->";
            for (int j = 0; j < n; ++j)
                if (adj[i][j]) cout << labels.names[j] << " ";
            cout << "\n";
        }
    }
};

/* ---- DFS (matrix) ---- */
void dfsHelper(const Graph &g, int v, int visited[]) {
    visited[v] = 1;
    cout << g.labels.names[v] << " ";
    for (int i = 0; i < g.n; ++i)
        if (g.adj[v][i] == 1 && !visited[i])
            dfsHelper(g, i, visited);
}

void dfs(const Graph &g, int start) {
    int visited[MAX_NODES] = {0};
    dfsHelper(g, start, visited);
    cout << "\n";
}

/* ---- BFS (matrix) ---- */
void bfs(const Graph &g, int start) {
    int visited[MAX_NODES] = {0};
    Queue q;
    q.insert(start);
    visited[start] = 1;
    while (!q.isEmpty()) {
        int v = q.remove();
        cout << g.labels.names[v] << " ";
        for (int i = 0; i < g.n; ++i)
            if (g.adj[v][i] == 1 && !visited[i]) {
                visited[i] = 1;
                q.insert(i);
            }
    }
    cout << "\n";
}

/* ---- Is there a path from source to dest? (BFS) ---- */
bool bfsPath(const Graph &g, int source, int dest) {
    int visited[MAX_NODES] = {0};
    Queue q;
    q.insert(source);
    visited[source] = 1;
    while (!q.isEmpty()) {
        int v = q.remove();
        if (v == dest) return true;
        for (int i = 0; i < g.n; ++i)
            if (g.adj[v][i] && !visited[i]) {
                visited[i] = 1;
                q.insert(i);
            }
    }
    return false;
}

/* ---- Connectivity: BFS from every vertex ---- */
bool bfsCon(const Graph &g) {
    for (int start = 0; start < g.n; ++start) {
        int visited[MAX_NODES] = {0};
        Queue q;
        q.insert(start);
        visited[start] = 1;
        while (!q.isEmpty()) {
            int v = q.remove();
            for (int i = 0; i < g.n; ++i)
                if (g.adj[v][i] && !visited[i]) {
                    visited[i] = 1;
                    q.insert(i);
                }
        }
        for (int i = 0; i < g.n; ++i)
            if (!visited[i]) return false;
    }
    return true;
}

/* ---- Cycle detection (connected undirected graph) ---- */
bool dfsCycleHelper(const Graph &g, int v, int visited[], int parent) {
    visited[v] = 1;
    for (int i = 0; i < g.n; ++i) {
        if (g.adj[v][i] && i != parent) {
            if (visited[i]) return true;
            if (dfsCycleHelper(g, i, visited, v)) return true;
        }
    }
    return false;
}

bool dfsCycle(const Graph &g) {
    int visited[MAX_NODES] = {0};
    return dfsCycleHelper(g, 0, visited, -1);
}

/* ---- Articulation points: remove each vertex, check connectivity ---- */
struct IntArray {
    int items[MAX_NODES];
    int count;
    IntArray() : count(0) {}
    void add(int x) { items[count++] = x; }
};

IntArray articulationPoints(const Graph &g) {
    IntArray result;
    for (int removed = 0; removed < g.n; ++removed) {
        int start = (removed == 0) ? 1 : 0;
        if (start >= g.n) continue;
        int visited[MAX_NODES] = {0};
        visited[removed] = 1;           // treat as deleted
        Queue q;
        q.insert(start);
        visited[start] = 1;
        while (!q.isEmpty()) {
            int v = q.remove();
            for (int i = 0; i < g.n; ++i)
                if (g.adj[v][i] && !visited[i]) {
                    visited[i] = 1;
                    q.insert(i);
                }
        }
        for (int i = 0; i < g.n; ++i)
            if (!visited[i]) { result.add(removed); break; }
    }
    return result;
}

/* ================= Adjacency list ================= */
struct Node {
    int data;                           // index of the connected vertex
    Node *next;
    Node(int d) : data(d), next(NULL) {}
};

struct AdjList {
    int n;
    Labels labels;
    Node *head[MAX_NODES];              // array of pointers to linked lists

    AdjList(int vertices = 0) : n(vertices) {
        for (int i = 0; i < MAX_NODES; ++i) head[i] = NULL;
    }

    ~AdjList() {
        for (int i = 0; i < n; ++i) {
            Node *t = head[i];
            while (t) {
                Node *next = t->next;
                delete t;
                t = next;
            }
        }
    }

    // insert at the end (keeps input order)
    void insertEnd(int i, int j) {
        Node *newNode = new Node(j);
        if (head[i] == NULL) { head[i] = newNode; return; }
        Node *t = head[i];
        while (t->next != NULL) t = t->next;
        t->next = newNode;
    }

    // insert at the front (O(1))
    void insertFront(int i, int j) {
        Node *newNode = new Node(j);
        newNode->next = head[i];
        head[i] = newNode;
    }

    // build the list from an existing matrix graph (same labels)
    void fromGraph(const Graph &g) {
        n = g.n;
        labels = g.labels;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (g.adj[i][j]) insertEnd(i, j);
    }

    int outdegree(int v) const {
        int count = 0;
        for (Node *t = head[v]; t != NULL; t = t->next) ++count;
        return count;
    }

    int indegree(int v) const {
        int count = 0;
        for (int i = 0; i < n; ++i)
            for (Node *t = head[i]; t != NULL; t = t->next)
                if (t->data == v) ++count;
        return count;
    }

    void display() const {
        for (int i = 0; i < n; ++i) {
            cout << labels.names[i] << "->";
            for (Node *t = head[i]; t != NULL; t = t->next)
                cout << labels.names[t->data] << " ";
            cout << "\n";
        }
    }
};

/* ---- DFS (list) ---- */
void dfsHelper(const AdjList &g, int v, int visited[]) {
    visited[v] = 1;
    cout << g.labels.names[v] << " ";
    for (Node *t = g.head[v]; t != NULL; t = t->next)
        if (!visited[t->data]) dfsHelper(g, t->data, visited);
}

void dfs(const AdjList &g, int start) {
    int visited[MAX_NODES] = {0};
    dfsHelper(g, start, visited);
    cout << "\n";
}

/* ---- BFS (list) ---- */
void bfs(const AdjList &g, int start) {
    int visited[MAX_NODES] = {0};
    Queue q;
    q.insert(start);
    visited[start] = 1;
    while (!q.isEmpty()) {
        int v = q.remove();
        cout << g.labels.names[v] << " ";
        for (Node *t = g.head[v]; t != NULL; t = t->next)
            if (!visited[t->data]) {
                visited[t->data] = 1;
                q.insert(t->data);
            }
    }
    cout << "\n";
}

/* ---- All paths from source to dest (DFS + backtracking) ---- */
struct Path {
    int nodes[MAX_NODES];
    int count;
    Path() : count(0) {}
};

void printPaths(const AdjList &g, int source, int dest, int visited[], Path &path) {
    visited[source] = 1;
    path.nodes[path.count++] = source;

    if (source == dest) {
        for (int i = 0; i < path.count; ++i)
            cout << g.labels.names[path.nodes[i]] << " ";
        cout << "\n";
    } else {
        for (Node *t = g.head[source]; t != NULL; t = t->next)
            if (!visited[t->data])
                printPaths(g, t->data, dest, visited, path);
    }

    // Backtrack
    --path.count;
    visited[source] = 0;
}

void dfsPath(const AdjList &g, int source, int dest) {
    int visited[MAX_NODES] = {0};
    Path path;
    printPaths(g, source, dest, visited, path);
}

/* ================= Demo ================= */
int main() {
    int n;
    cout << "Enter the number of vertices: ";
    cin >> n;
    if (n <= 0 || n > MAX_NODES) {
        cout << "Number of vertices must be between 1 and " << MAX_NODES << ".\n";
        return 1;
    }

    Graph g(n);
    g.labels.read(n);                   // user types each vertex value

    char ans;
    cout << "Is the graph undirected? (y/n): ";
    cin >> ans;
    g.undirected = (ans == 'y' || ans == 'Y');

    g.create();

    int choice;
    do {
        cout << "\nMAIN MENU\n"
                "1.  Indegree of a vertex\n"
                "2.  Outdegree of a vertex\n"
                "3.  Display matrix\n"
                "4.  DFS traversal\n"
                "5.  BFS traversal\n"
                "6.  Path exists? (BFS)\n"
                "7.  Connected?\n"
                "8.  Cycle present? (undirected, connected)\n"
                "9.  Articulation points\n"
                "10. Display adjacency list\n"
                "11. All paths between two vertices\n"
                "12. Exit\n";
        cin >> choice;

        int v, s, d;
        switch (choice) {
            case 1:
                v = askVertex(g.labels, "Vertex: ");
                if (v != -1) cout << "Indegree: " << g.indegree(v) << "\n";
                break;
            case 2:
                v = askVertex(g.labels, "Vertex: ");
                if (v != -1) cout << "Outdegree: " << g.outdegree(v) << "\n";
                break;
            case 3: g.display(); break;
            case 4:
                v = askVertex(g.labels, "Enter source vertex: ");
                if (v != -1) dfs(g, v);
                break;
            case 5:
                v = askVertex(g.labels, "Enter source vertex: ");
                if (v != -1) bfs(g, v);
                break;
            case 6:
                s = askVertex(g.labels, "Source vertex: ");
                d = askVertex(g.labels, "Destination vertex: ");
                if (s != -1 && d != -1)
                    cout << (bfsPath(g, s, d) ? "Path exists\n" : "No path\n");
                break;
            case 7:
                cout << (bfsCon(g) ? "Connected\n" : "Not connected\n");
                break;
            case 8:
                cout << (dfsCycle(g) ? "Cycle present\n" : "No cycle\n");
                break;
            case 9: {
                IntArray ap = articulationPoints(g);
                if (ap.count == 0) cout << "No articulation points\n";
                else {
                    cout << "Articulation points: ";
                    for (int i = 0; i < ap.count; ++i)
                        cout << g.labels.names[ap.items[i]] << " ";
                    cout << "\n";
                }
                break;
            }
            case 10: {
                AdjList list;
                list.fromGraph(g);
                list.display();
                break;
            }
            case 11:
                s = askVertex(g.labels, "Source vertex: ");
                d = askVertex(g.labels, "Destination vertex: ");
                if (s != -1 && d != -1) {
                    AdjList list;
                    list.fromGraph(g);
                    dfsPath(list, s, d);
                }
                break;
        }
    } while (choice != 12);
    return 0;
}
