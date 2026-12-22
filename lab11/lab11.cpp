#include <iostream>
#include <vector>
#include <queue>
#include <stack>
using namespace std;

// ==================== ГРАФ: МАТРИЦА СМЕЖНОСТИ (вариант 14) ====================
class GraphMatrix {
private:
    int V;
    vector<vector<int>> adj;

    void DFS_util(int v, vector<bool>& vis) {
        vis[v] = true;
        cout << v << " ";
        for (int u = 0; u < V; u++)
            if (adj[v][u] && !vis[u]) DFS_util(u, vis);
    }

public:
    GraphMatrix(int n) : V(n), adj(n, vector<int>(n, 0)) {}

    // Добавление ребра
    void addEdge(int u, int v) {
        adj[u][v] = adj[v][u] = 1;
    }

    // Удаление ребра (особенность варианта 14)
    void removeEdge(int u, int v) {
        adj[u][v] = adj[v][u] = 0;
    }

    void print() {
        cout << "Матрица смежности:\n   ";
        for (int i = 0; i < V; i++) cout << i << " ";
        cout << "\n";
        for (int i = 0; i < V; i++) {
            cout << i << ": ";
            for (int j = 0; j < V; j++) cout << adj[i][j] << " ";
            cout << "\n";
        }
    }

    // ==================== DFS (рекурсивный) ====================
    void DFS(int start) {
        vector<bool> vis(V, false);
        cout << "DFS: ";
        DFS_util(start, vis);
        cout << "\n";
    }

    // ==================== BFS ====================
    void BFS(int start) {
        vector<bool> vis(V, false);
        queue<int> q;
        vis[start] = true; q.push(start);
        cout << "BFS: ";
        while (!q.empty()) {
            int v = q.front(); q.pop();
            cout << v << " ";
            for (int u = 0; u < V; u++)
                if (adj[v][u] && !vis[u]) { vis[u] = true; q.push(u); }
        }
        cout << "\n";
    }

    // ==================== Есть ли путь между вершинами ====================
    bool hasPath(int a, int b) {
        if (a == b) return true;
        vector<bool> vis(V, false);
        queue<int> q;
        vis[a] = true; q.push(a);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (int u = 0; u < V; u++)
                if (adj[v][u] && !vis[u]) {
                    if (u == b) return true;
                    vis[u] = true; q.push(u);
                }
        }
        return false;
    }
};

// ==================== ДЕМОНСТРАЦИЯ ====================
int main() {
    cout << "=== Лабораторная 11, вариант 14 (матрица смежности, неориент., удаление рёбер) ===\n\n";

    GraphMatrix g(6);
    g.addEdge(0, 1);
    g.addEdge(0, 3);
    g.addEdge(1, 2);
    g.addEdge(2, 4);
    g.addEdge(3, 5);
    g.addEdge(4, 5);

    g.print();

    cout << "\n--- Обходы графа (старт 0) ---\n";
    g.DFS(0);
    g.BFS(0);

    cout << "\n--- Проверка пути ---\n";
    cout << "Путь 0->5: " << (g.hasPath(0, 5) ? "есть" : "нет") << "\n";
    cout << "Путь 1->4: " << (g.hasPath(1, 4) ? "есть" : "нет") << "\n";

    cout << "\n--- Удаление ребра (4,5) ---\n";
    g.removeEdge(4, 5);
    g.print();

    cout << "\nПосле удаления ребра:\n";
    cout << "Путь 0->5: " << (g.hasPath(0, 5) ? "есть" : "нет") << "\n";
    cout << "Путь 3->5: " << (g.hasPath(3, 5) ? "есть" : "нет") << "\n";

    return 0;
}