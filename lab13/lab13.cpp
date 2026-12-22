#include <iostream>
#include <vector>
#include <queue>
#include <numeric>
#include <algorithm>
#include <random>
#include <chrono>
using namespace std;
using Clock = chrono::high_resolution_clock;

// ==================== DSU ====================
struct DSU {
    vector<int> p, r;
    DSU(int n) : p(n), r(n, 0) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (r[a] < r[b]) swap(a, b);
        p[b] = a; if (r[a] == r[b]) r[a]++;
        return true;
    }
};

// ==================== РЕБРО ====================
struct Edge {
    int u, v, w;
    bool operator<(const Edge& o) const { return w < o.w; }
};

// ==================== ГРАФ ====================
class Graph {
    int V;
    vector<vector<pair<int,int>>> adj; // {сосед, вес}
    vector<Edge> edges;

public:
    Graph(int n) : V(n), adj(n) {}

    void addEdge(int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
        edges.push_back({u, v, w});
    }

    // ==================== ПРИМ (priority_queue) ====================
    // Возвращает {вес MST, вектор рёбер MST}; -1 если граф несвязный
    pair<int, vector<Edge>> prim(int start = 0) {
        vector<bool> inMST(V, false);
        vector<Edge> mst;
        int total = 0, count = 0;
        using P = pair<int, pair<int,int>>; // {вес, {u, v}}
        priority_queue<P, vector<P>, greater<P>> pq;

        auto addEdges = [&](int u) {
            for (auto [v, w] : adj[u])
                if (!inMST[v]) pq.push({w, {u, v}});
        };

        inMST[start] = true; addEdges(start);
        while (!pq.empty() && count < V - 1) {
            auto [w, uv] = pq.top(); pq.pop();
            int u = uv.first, v = uv.second;
            if (inMST[v]) continue;
            inMST[v] = true; total += w; count++;
            mst.push_back({u, v, w});
            addEdges(v);
        }
        return {count == V - 1 ? total : -1, mst};
    }

    // ==================== КРАСКАЛ (с DSU, обработка нескольких компонент) ====================
    // Возвращает {вес MST, вектор рёбер MST, компоненты связности если граф несвязный}
    pair<int, vector<Edge>> kruskal() {
        vector<Edge> sorted = edges;
        sort(sorted.begin(), sorted.end());
        DSU dsu(V);
        vector<Edge> mst;
        int total = 0;

        for (auto& e : sorted) {
            if (dsu.unite(e.u, e.v)) {
                total += e.w;
                mst.push_back(e);
                if ((int)mst.size() == V - 1) break;
            }
        }

        if ((int)mst.size() != V - 1) {
            // Обработка нескольких компонент связности (вариант 14)
            cout << "\n[Краскал] Граф несвязный. Компоненты связности:\n";
            vector<vector<int>> comps(V);
            for (int i = 0; i < V; i++) comps[dsu.find(i)].push_back(i);
            int idx = 0;
            for (auto& c : comps) if (!c.empty()) {
                cout << "  Компонента " << ++idx << ": ";
                for (int x : c) cout << x << " ";
                cout << "\n";
            }
            return {-1, mst};
        }
        return {total, mst};
    }

    // ==================== ПРОКЛАДКА СЕТЕЙ (Часть 3) ====================
    void buildNetwork(const vector<string>& cityNames) {
        auto [w, mst] = kruskal();
        cout << "\n=== Прокладка сетей между городами ===\n";
        if (w == -1) {
            cout << "Нельзя соединить все города (граф несвязный)\n";
            return;
        }
        cout << "Минимальная стоимость: " << w << "\n";
        cout << "Дороги для строительства:\n";
        for (auto& e : mst)
            cout << "  " << cityNames[e.u] << " - " << cityNames[e.v]
                 << " (" << e.w << ")\n";
    }
};

// ==================== ТЕСТ ПРОИЗВОДИТЕЛЬНОСТИ (V=500) ====================
void benchmark(int N = 500, int edgeDensity = 20) {
    mt19937 rng(42);
    Graph g(N);
    uniform_int_distribution<int> wd(1, 100), ed(0, 100);
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++)
            if (ed(rng) < edgeDensity) g.addEdge(i, j, wd(rng));

    auto t0 = Clock::now();
    auto [w1, _1] = g.prim(0);
    auto t1 = Clock::now();
    auto [w2, _2] = g.kruskal();
    auto t2 = Clock::now();

    auto ms = [](auto a, auto b) {
        return chrono::duration<double, milli>(b - a).count();
    };
    cout << "\n=== Бенчмарк (V=" << N << ", плотность=" << edgeDensity << "%) ===\n";
    cout << "Прим:     " << ms(t0, t1) << " ms, вес=" << w1 << "\n";
    cout << "Краскал:  " << ms(t1, t2) << " ms, вес=" << w2 << "\n";
}

// ==================== MAIN ====================
int main() {
    // Демонстрация на примере из задания (Часть 3)
    // A=0, B=1, C=2, D=3, E=4, F=5
    Graph demo(6);
    vector<string> names = {"A", "B", "C", "D", "E", "F"};
    demo.addEdge(0, 1, 4); // A-B
    demo.addEdge(0, 2, 3); // A-C
    demo.addEdge(1, 2, 2); // B-C
    demo.addEdge(1, 3, 2); // B-D
    demo.addEdge(2, 4, 3); // C-E
    demo.addEdge(3, 4, 5); // D-E
    demo.addEdge(4, 5, 5); // E-F

    auto [wp, mp] = demo.prim(0);
    cout << "=== Прим (priority_queue) ===\n";
    cout << "Вес MST: " << wp << "\n";
    for (auto& e : mp)
        cout << "  " << names[e.u] << "-" << names[e.v] << " (" << e.w << ")\n";

    auto [wk, mk] = demo.kruskal();
    cout << "\n=== Краскал (DSU) ===\n";
    cout << "Вес MST: " << wk << "\n";
    for (auto& e : mk)
        cout << "  " << names[e.u] << "-" << names[e.v] << " (" << e.w << ")\n";

    demo.buildNetwork(names);

    // Бенчмарк (V=500) — вариант 14 часть 1
    benchmark(500, 20);

    return 0;
}