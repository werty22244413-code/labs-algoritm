#include <iostream>
#include <vector>
#include <queue>
#include <chrono>
#include <algorithm>
#include <random>
#include <iomanip>

using namespace std;
using namespace chrono;

//РЕКУРСИВНЫЕ ЗАДАЧИ 

// 1. Факториал
long long factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

// 2. Фибоначчи (рекурсивно, с мемоизацией для практичности)
long long fibMemo(int n, vector<long long>& memo) {
    if (n <= 1) return n;
    if (memo[n] != -1) return memo[n];
    return memo[n] = fibMemo(n - 1, memo) + fibMemo(n - 2, memo);
}
long long fibonacci(int n) {
    vector<long long> memo(n + 1, -1);
    return fibMemo(n, memo);
}

// 3. Определитель 3x3 рекурсивно через разложение по первой строке
long long det3(const vector<vector<long long>>& m) {
    auto det2 = [](long long a, long long b, long long c, long long d) {
        return a * d - b * c;
    };
    long long d = 0;
    for (int j = 0; j < 3; ++j) {
        vector<vector<long long>> sub(2, vector<long long>(2));
        int r = 0;
        for (int i = 1; i < 3; ++i) {
            int c = 0;
            for (int k = 0; k < 3; ++k) {
                if (k == j) continue;
                sub[r][c++] = m[i][k];
            }
            ++r;
        }
        long long sign = (j % 2 == 0) ? 1 : -1;
        d += sign * m[0][j] * det2(sub[0][0], sub[0][1], sub[1][0], sub[1][1]);
    }
    return d;
}

// 4. Лабиринт: BFS для кратчайшего пути 
struct Point { int x, y; };

int shortestPath(vector<vector<char>>& maze, Point start, Point finish) {
    int n = maze.size(), m = maze[0].size();
    vector<vector<int>> dist(n, vector<int>(m, -1));
    queue<Point> q;
    q.push(start);
    dist[start.x][start.y] = 0;

    int dx[] = {1, -1, 0, 0};
    int dy[] = {0, 0, 1, -1};

    while (!q.empty()) {
        Point p = q.front(); q.pop();
        if (p.x == finish.x && p.y == finish.y)
            return dist[p.x][p.y];

        for (int d = 0; d < 4; ++d) {
            int nx = p.x + dx[d], ny = p.y + dy[d];
            if (nx >= 0 && nx < n && ny >= 0 && ny < m &&
                maze[nx][ny] != '#' && dist[nx][ny] == -1) {
                dist[nx][ny] = dist[p.x][p.y] + 1;
                q.push({nx, ny});
            }
        }
    }
    return -1;
}

// СОРТИРОВКИ 

void bubbleSort(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; ++j) {
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void insertionSort(vector<int>& a) {
    int n = a.size();
    for (int i = 1; i < n; ++i) {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            --j;
        }
        a[j + 1] = key;
    }
}

void selectionSort(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[minIdx]) minIdx = j;
        if (minIdx != i) swap(a[i], a[minIdx]);
    }
}

//ИЗМЕРЕНИЕ 

template <typename F>
long long measure(F sortFunc, vector<int> arr) {
    auto start = high_resolution_clock::now();
    sortFunc(arr);
    auto end = high_resolution_clock::now();
    return duration_cast<microseconds>(end - start).count();
}

int main() {
    cout << "=== РЕКУРСИВНЫЕ ЗАДАЧИ (ВАРИАНТ 14) ===\n";
    cout << "5! = " << factorial(5) << "\n";
    cout << "Fib(10) = " << fibonacci(10) << "\n";

    vector<vector<long long>> m = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    cout << "det(3x3) = " << det3(m) << "\n";

    vector<vector<char>> maze = {
        {'S', '.', '#', '.', '.'},
        {'#', '.', '#', '.', '#'},
        {'.', '.', '.', '#', '.'},
        {'#', '#', '.', '.', '.'},
        {'.', '.', '#', '.', 'F'}
    };
    cout << "Кратчайший путь: " << shortestPath(maze, {0, 0}, {4, 4}) << " шагов\n";

    cout << "\n=== СРАВНЕНИЕ СОРТИРОВОК С std::sort ===\n";
    const int N = 10000;
    vector<int> base(N);
    mt19937 rng(42);
    for (int& x : base) x = rng() % N;

    cout << "N = " << N << "\n";
    cout << "Bubble:    " << measure(bubbleSort, base) << " мкс\n";
    cout << "Insertion: " << measure(insertionSort, base) << " мкс\n";
    cout << "Selection: " << measure(selectionSort, base) << " мкс\n";
    cout << "std::sort: " << measure([](vector<int>& v){ sort(v.begin(), v.end()); }, base) << " мкс\n";

    return 0;
}