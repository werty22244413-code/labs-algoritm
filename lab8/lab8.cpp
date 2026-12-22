#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <algorithm>
#include <random>
#include <iomanip>

using namespace std;
using namespace chrono;

//  ДВОИЧНЫЙ ПОИСК (Итеративный
int binarySearch(const vector<int>& arr, int target) {
    int left = 0, right = arr.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return mid;
        if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

// ХЕШ-ТАБЛИЦА (Линейное пробирование + Динамическое расширение) 
class HashTable {
private:
    struct Entry {
        int key;
        bool occupied;
        bool deleted; // Флаг для корректного удаления (lazy deletion)
    };
    vector<Entry> table;
    int count;
    int capacity;

    int hash(int key, int cap) const { return abs(key) % cap; }

    // Динамическое расширение (Рехеширование)
    void rehash() {
        int newCap = capacity * 2;
        vector<Entry> newTable(newCap, {0, false, false});
        for (const auto& e : table) {
            if (e.occupied && !e.deleted) {
                int idx = hash(e.key, newCap);
                while (newTable[idx].occupied) {
                    idx = (idx + 1) % newCap;
                }
                newTable[idx] = {e.key, true, false};
            }
        }
        table = move(newTable);
        capacity = newCap;
    }

public:
    HashTable(int cap = 10) : capacity(cap), count(0) {
        table.resize(capacity, {0, false, false});
    }

    void insert(int key) {
        if (count * 2 >= capacity) rehash(); // Коэффициент загрузки 0.5
        
        int idx = hash(key, capacity);
        while (table[idx].occupied && !table[idx].deleted) {
            if (table[idx].key == key) return; // Уже есть
            idx = (idx + 1) % capacity;
        }
        if (!table[idx].occupied) count++;
        table[idx] = {key, true, false};
    }

    bool find(int key) const {
        int idx = hash(key, capacity);
        int start = idx;
        while (table[idx].occupied) {
            if (!table[idx].deleted && table[idx].key == key) return true;
            idx = (idx + 1) % capacity;
            if (idx == start) break;
        }
        return false;
    }

    void remove(int key) {
        int idx = hash(key, capacity);
        int start = idx;
        while (table[idx].occupied) {
            if (!table[idx].deleted && table[idx].key == key) {
                table[idx].deleted = true;
                count--;
                return;
            }
            idx = (idx + 1) % capacity;
            if (idx == start) break;
        }
    }
};

// СРАВНИТЕЛЬНЫЙ АНАЛИЗ 
void runTest(int N) {
    vector<int> arr(N);
    HashTable ht(N);
    for (int i = 0; i < N; i++) {
        arr[i] = i;
        ht.insert(i);
    }
    sort(arr.begin(), arr.end());

    // Генерация запросов (половина есть, половина нет)
    vector<int> queries(100000);
    mt19937 rng(42);
    uniform_int_distribution<int> dist(0, N * 1.5);
    for (int& q : queries) q = dist(rng);

    // Замер бинарного поиска
    auto start = high_resolution_clock::now();
    for (int q : queries) binarySearch(arr, q);
    auto end = high_resolution_clock::now();
    auto timeBin = duration_cast<microseconds>(end - start).count();

    // Замер хеш-таблицы
    start = high_resolution_clock::now();
    for (int q : queries) ht.find(q);
    end = high_resolution_clock::now();
    auto timeHash = duration_cast<microseconds>(end - start).count();

    cout << fixed << setprecision(2);
    cout << "N = " << setw(6) << N 
         << " | Бинарный: " << setw(6) << timeBin << " мкс" 
         << " | Хеш-таблица: " << setw(6) << timeHash << " мкс\n";
}

int main() {
    cout << "--- Сравнение производительности (100 000 запросов) ---\n";
    runTest(1000);
    runTest(10000);
    runTest(100000);
    return 0;