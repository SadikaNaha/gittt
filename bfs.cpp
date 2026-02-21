#include <iostream>
using namespace std;

int main() {
    int v, e;
    cout << "Enter number of vertices: ";
    cin >> v;

    cout << "Enter number of edges: ";
    cin >> e;

    int **g = new int*[v + 1];
    for (int i = 1; i <= v; i++) {
        g[i] = new int[v + 1];
        for (int j = 1; j <= v; j++)
            g[i][j] = 0;
    }

    int a, b;
    cout << "Enter edges (u v):\n";
    for (int i = 0; i < e; i++) {
        cin >> a >> b;
        g[a][b] = 1;
        g[b][a] = 1;
    }

    int *vis = new int[v + 1]{0};
    int *dist = new int[v + 1];
    for (int i = 1; i <= v; i++)
        dist[i] = -1;

    int src;
    cout << "Enter source node: ";
    cin >> src;

    int *q = new int[v + 1];
    int f = 0, r = -1;

    q[++r] = src;
    vis[src] = 1;
    dist[src] = 0;

    while (f <= r) {
        int x = q[f++];
        for (int i = 1; i <= v; i++) {
            if (g[x][i] && !vis[i]) {
                vis[i] = 1;
                dist[i] = dist[x] + 1;
                q[++r] = i;
            }
        }
    }

    cout << "\nShortest distance from source " << src << ":\n";
    for (int i = 1; i <= v; i++)
        cout << "Node " << i << ": " << dist[i] << endl;

    return 0;
}
