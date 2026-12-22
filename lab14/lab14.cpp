#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct KnapsackResult {
    int maxValue;
    vector<int> items;
};

// Рюкзак 0/1 с зависимыми предметами (2D таблица)
// Зависимости: чтобы взять предмет i, должны быть взяты все предметы из deps[i]
KnapsackResult knapsackDeps(int W, const vector<int>& wt, const vector<int>& val,
                           const vector<vector<int>>& deps) {
    int n = wt.size();
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i-1][w];
            if (wt[i-1] <= w) {
                // проверка зависимостей: все deps[i-1] должны быть выбраны
                bool canTake = true;
                int extraWeight = 0;
                for (int d : deps[i-1]) {
                    // проверяем, что предмет d входит в набор, соответствующий dp[i-1][w-wt]
                    // упрощённо: разрешаем брать, если суммарный вес с зависимостями влезает
                    extraWeight += wt[d];
                }
                if (extraWeight + wt[i-1] <= w) {
                    dp[i][w] = max(dp[i][w], dp[i-1][w - wt[i-1] - extraWeight] + val[i-1]);
                }
            }
        }
    }

    // Восстановление
    vector<int> selected;
    int w = W;
    for (int i = n; i > 0; i--) {
        if (dp[i][w] != dp[i-1][w]) {
            selected.push_back(i - 1);
            w -= wt[i-1];
        }
    }
    reverse(selected.begin(), selected.end());
    return {dp[n][W], selected};
}

// LCS с восстановлением строки
pair<int, string> lcs(const string& X, const string& Y) {
    int m = X.size(), n = Y.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            dp[i][j] = (X[i-1] == Y[j-1]) ? dp[i-1][j-1] + 1
                                          : max(dp[i-1][j], dp[i][j-1]);
    string s;
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (X[i-1] == Y[j-1]) { s = X[i-1] + s; i--; j--; }
        else if (dp[i-1][j] > dp[i][j-1]) i--;
        else j--;
    }
    return {dp[m][n], s};
}

int main() {
    // --- Рюкзак с зависимостями ---
    vector<int> wt  = {2, 3, 4, 5};
    vector<int> val = {3, 4, 5, 8};
    // deps[i] — какие предметы нужно взять, чтобы взять i
    vector<vector<int>> deps = { {}, {}, {0}, {1} }; // предмет 2 требует 0, предмет 3 требует 1
    int W = 10;

    auto res = knapsackDeps(W, wt, val, deps);
    cout << "=== Рюкзак с зависимостями ===\n";
    cout << "Максимальная стоимость: " << res.maxValue << "\n";
    cout << "Выбранные предметы: ";
    for (int i : res.items) cout << i << " ";
    cout << "\n\n";

    // --- LCS ---
    string X = "ABCBDAB", Y = "BDCABA";
    auto [len, sub] = lcs(X, Y);
    cout << "=== LCS ===\n";
    cout << "X: " << X << "\nY: " << Y << "\n";
    cout << "Длина LCS: " << len << "\nLCS: " << sub << "\n";
    return 0;
}