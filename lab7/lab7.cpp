#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>

using namespace std;

// --- ФАЗА MAP ---
// Обрабатывает один "чанк" данных (имитация узла в MapReduce)
vector<int> mapNode(const vector<int>& chunk) {
    vector<int> sortedChunk = chunk;
    sort(sortedChunk.begin(), sortedChunk.end()); // Сортировка на узле
    return sortedChunk;
}

// --- ФАЗА REDUCE ---
// Слияние двух отсортированных потоков (стандартный merge)
vector<int> mergeVectors(const vector<int>& a, const vector<int>& b) {
    vector<int> res;
    res.reserve(a.size() + b.size());
    int i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        if (a[i] <= b[j]) res.push_back(a[i++]);
        else res.push_back(b[j++]);
    }
    while (i < a.size()) res.push_back(a[i++]);
    while (j < b.size()) res.push_back(b[j++]);
    return res;
}

// Драйвер MapReduce
vector<int> mapReduceSort(vector<int>& data, int numNodes) {
    int chunkSize = data.size() / numNodes;
    
    // 1. Map: Разбиваем данные и отправляем на "узлы"
    vector<vector<int>> intermediateResults;
    for (int i = 0; i < numNodes; ++i) {
        int start = i * chunkSize;
        int end = (i == numNodes - 1) ? data.size() : start + chunkSize;
        vector<int> chunk(data.begin() + start, data.begin() + end);
        intermediateResults.push_back(mapNode(chunk)); // Каждый узел сортирует свой кусок
    }

    // 2. Reduce: Иерархическое слияние результатов
    while (intermediateResults.size() > 1) {
        vector<vector<int>> nextLevel;
        for (size_t i = 0; i < intermediateResults.size(); i += 2) {
            if (i + 1 < intermediateResults.size()) {
                nextLevel.push_back(mergeVectors(intermediateResults[i], intermediateResults[i+1]));
            } else {
                nextLevel.push_back(intermediateResults[i]);
            }
        }
        intermediateResults = nextLevel;
    }
    return intermediateResults[0];
}

int main() {
    // Генерация больших данных (1 000 000 элементов)
    const int N = 1000000;
    vector<int> data(N);
    mt19937 gen(42);
    uniform_int_distribution<> dis(1, 1000000);
    for (int& x : data) x = dis(gen);

    // Настройки кластера (количество чанков)
    int numNodes = 16; 

    cout << "Запуск MapReduce сортировки для " << N << " элементов..." << endl;
    
    auto start = chrono::high_resolution_clock::now();
    vector<int> sortedData = mapReduceSort(data, numNodes);
    auto end = chrono::high_resolution_clock::now();
    
    chrono::duration<double> diff = end - start;
    
    // Проверка корректности
    bool isSorted = is_sorted(sortedData.begin(), sortedData.end());
    
    cout << "Узлов (чанков): " << numNodes << endl;
    cout << "Время выполнения: " << diff.count() << " сек" << endl;
    cout << "Данные отсортированы корректно: " << (isSorted ? "Да" : "Нет") << endl;

    return 0;
}