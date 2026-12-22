#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

const int INF = 1e9;

class Graph {
    int V;
    vector<vector<pair<int, int>>> adj; // список смежности для Дейкстры: {сосед, вес}
    vector<vector<int>> mat;            // матрица смежности для Флойда

public:
    Graph(int n) : V(n), adj(n), mat(n, vector<int>(n, INF)) {
        for (int i = 0; i < V; i++) mat[i][i] = 0;
    }

    // Добавление ориентированного ребра (если неориентированный, добавьте дважды)
    void addEdge(int u, int v, int w) {
        adj[u].push_back({v, w});
        mat[u][v] = w;
    }

    // ==================== АЛГОРИТМ ДЕЙКСТРЫ ====================
    // Возвращает: вектор расстояний, вектор предков, вектор путей ко всем вершинам
    void dijkstra(int start) {
        vector<int> dist(V, INF), prev(V, -1);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        
        dist[start] = 0;
        pq.push({0, start});

        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d > dist[u]) continue;

            for (auto [v, w] : adj[u]) {
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    prev[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        cout << "=== Дейкстра (старт " << start << ") ===\n";
        for (int i = 0; i < V; i++) {
            cout << "До " << i << ": ";
            if (dist[i] == INF) { cout << "недостижимо\n"; continue; }
            cout << dist[i] << " (путь: ";
            vector<int> path = getPath(prev, i, start);
            for (int j = 0; j < path.size(); j++) cout << path[j] << (j + 1 < path.size() ? "->" : "");
            cout << ")\n";
        }
    }

    // ==================== АЛГОРИТМ ФЛОЙДА-УОРШЕЛЛА ====================
    void floydWarshall() {
        vector<vector<int>> dist = mat;
        vector<vector<int>> next(V, vector<int>(V, -1));
        
        for (int i = 0; i < V; i++)
            for (int j = 0; j < V; j++)
                if (dist[i][j] != INF) next[i][j] = j;

        for (int k = 0; k < V; k++)
            for (int i = 0; i < V; i++)
                for (int j = 0; j < V; j++)
                    if (dist[i][k] != INF && dist[k][j] != INF && dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        next[i][j] = next[i][k];
                    }

        // Проверка на отрицательные циклы
        bool negCycle = false;
        for (int i = 0; i < V; i++) if (dist[i][i] < 0) negCycle = true;
        
        cout << "\n=== Флойд-Уоршелл ===\n";
        if (negCycle) cout << "ВНИМАНИЕ: обнаружен отрицательный цикл!\n";

        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (i == j) continue;
                if (dist[i][j] == INF) { cout << i << "->" << j << ": недостижимо\n"; continue; }
                cout << i << "->" << j << ": " << dist[i][j] << " (путь: ";
                if (next[i][j] == -1) cout << "нет";
                else {
                    int cur = i;
                    while (cur != j) { cout << cur << "->"; cur = next[cur][j]; }
                    cout << j;
                }
                cout << ")\n";
            }
        }
    }

private:
    vector<int> getPath(const vector<int>& prev, int v, int start) {
        vector<int> path;
        for (int cur = v; cur != -1; cur = prev[cur]) {
            path.push_back(cur);
            if (cur == start) break;
        }
        reverse(path.begin(), path.end());
        return path;
    }
};

int main() {
    // Граф из 5 вершин, веса положительные
    Graph g(5);
    g.addEdge(0, 1, 2);
    g.addEdge(0, 2, 5);
    g.addEdge(1, 2, 1);
    g.addEdge(1, 3, 6);
    g.addEdge(2, 3, 2);
    g.addEdge(2, 4, 3);
    g.addEdge(3, 4, 1);

    g.dijkstra(0);
    g.floydWarshall();

    return 0;
}