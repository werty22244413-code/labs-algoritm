#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <chrono>
#include <random>
using namespace std;

vector<int> prefixFunc(const string& s) {
    int n = s.size();
    vector<int> pi(n);
    for (int i = 1; i < n; ++i) {
        int j = pi[i-1];
        while (j > 0 && s[i] != s[j]) j = pi[j-1];
        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }
    return pi;
}

vector<int> kmpSearch(const string& text, const string& pat) {
    vector<int> pos;
    int n = text.size(), m = pat.size();
    if (m == 0 || m > n) return pos;
    vector<int> pi = prefixFunc(pat);
    for (int i = 0, j = 0; i < n; ++i) {
        while (j > 0 && text[i] != pat[j]) j = pi[j-1];
        if (text[i] == pat[j]) ++j;
        if (j == m) { pos.push_back(i - m + 1); j = pi[j-1]; }
    }
    return pos;
}

vector<int> naiveSearch(const string& text, const string& pat) {
    vector<int> pos;
    int n = text.size(), m = pat.size();
    for (int i = 0; i <= n - m; ++i) {
        bool ok = true;
        for (int j = 0; j < m && ok; ++j)
            if (text[i+j] != pat[j]) ok = false;
        if (ok) pos.push_back(i);
    }
    return pos;
}

string genRandom(int len, int alpha = 2) {
    string r;
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> d(0, alpha - 1);
    for (int i = 0; i < len; ++i) r += 'a' + d(gen);
    return r;
}

int main() {
    // 1. Поиск в файле
    string filename = "input.txt";
    {
        ofstream f(filename);
        f << "ababcababababcaabababcaababc";
    }
    string text, line, pattern = "abab";
    ifstream in(filename);
    while (getline(in, line)) text += line;
    in.close();

    cout << "Текст: " << text << "\nОбразец: " << pattern << "\n";
    auto pos = kmpSearch(text, pattern);
    cout << "Вхождения на позициях: ";
    for (int p : pos) cout << p << " ";
    cout << "\nВсего: " << pos.size() << "\n";

    // 2. Сравнение с наивным
    cout << "\n=== Сравнение алгоритмов ===\n";
    cout << "Длина\tНаивный(мкс)\tКМП(мкс)\n";
    for (int n : {1000, 2000, 5000, 10000, 20000}) {
        string t = genRandom(n);
        auto t1 = chrono::high_resolution_clock::now();
        auto r1 = naiveSearch(t, pattern);
        auto t2 = chrono::high_resolution_clock::now();
        auto r2 = kmpSearch(t, pattern);
        auto t3 = chrono::high_resolution_clock::now();
        auto d1 = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
        auto d2 = chrono::duration_cast<chrono::microseconds>(t3 - t2).count();
        cout << n << "\t" << d1 << "\t\t" << d2 << "\n";
    }
    return 0;
}