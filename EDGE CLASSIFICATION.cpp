#include <iostream>
using namespace std;

int V, E;
int graph[10][10];
int visited[10];
int inStack[10];
int parent[10];

int stk[10];
int top = -1;

void push(int x) {
    stk[++top] = x;
    inStack[x] = 1;
}

void pop() {
    inStack[stk[top--]] = 0;
}


int isDescendant(int u, int v) {
    while (v != -1) {
        if (v == u) return 1;
        v = parent[v];
    }
    return 0;
}


void DFS(int u) {
    visited[u] = 1;
    push(u);

    for (int v = 1; v <= V; v++) {
        if (graph[u][v]) {

            if (!visited[v]) {
                parent[v] = u;
                cout << "Edge_" << u << v << ": TE" << endl;
                DFS(v);
            }

            else if (inStack[v]) {
                cout << "Edge_" << u << v << ": BE" << endl;
                cout << "Cycle created due to edge " << u << v << endl;
            }

            else if (isDescendant(u, v)) {
                cout << "Edge_" << u << v << ": FE" << endl;
            }

            else {
                cout << "Edge_" << u << v << ": CE" << endl;
            }
        }
    }
    pop();
}

int main() {
    cout << "Number of vertex: ";
    cin >> V;

    cout << "Number of edges: ";
    cin >> E;

    for (int i = 1; i <= V; i++) {
        visited[i] = 0;
        inStack[i] = 0;
        parent[i] = -1;
        for (int j = 1; j <= V; j++)
            graph[i][j] = 0;
    }

    int a, b;
    cout << "Enter edges (u v):\n";
    for (int i = 0; i < E; i++) {
        cin >> a >> b;
        graph[a][b] = 1;
    }

    for (int i = 1; i <= V; i++) {
        if (!visited[i]) {
            DFS(i);
        }
    }

    return 0;
}
