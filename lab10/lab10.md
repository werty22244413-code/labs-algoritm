# Лабораторная работа №10

**Студент:** Черников Роман Сергеевич  
**Группа:** ПИЖ-6-о-25-1  
**Дисциплина:** Алгоритмы и структуры данных  
**Вариант:** 14  
**Уровень:** Продвинутый

---

## Цель работы

1. Реализовать самобалансирующееся AVL-дерево с операциями
вставки, удаления и поиска
2. Освоить механизмы балансировки: малые и большие повороты
(правый, левый, правый-левый, левый-правый)
3. Изучить структуру данных «префиксное дерево» (Trie) для
эффективного хранения и поиска строк
4. Реализовать операции вставки, поиска и удаления в Trie
5. Сравнить производительность AVL-дерева, BST и Trie для
различных типов данных
## Код программы

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <random>
using namespace std;
using Clock = chrono::high_resolution_clock;

// AVL-ДЕРЕВО 
struct AVLNode {
    int key, height = 1, cnt = 1;   // cnt — счётчик вхождений (для частотного словаря)
    AVLNode *l = nullptr, *r = nullptr;
    AVLNode(int k) : key(k) {}
};

class AVL {
    AVLNode* root = nullptr;

    int h(AVLNode* n) { return n ? n->height : 0; }
    int bf(AVLNode* n) { return n ? h(n->l) - h(n->r) : 0; }
    void upd(AVLNode* n) { if (n) n->height = 1 + max(h(n->l), h(n->r)); }

    AVLNode* rotR(AVLNode* y) {                 // правый поворот
        AVLNode* x = y->l; y->l = x->r; x->r = y;
        upd(y); upd(x); return x;
    }
    AVLNode* rotL(AVLNode* x) {                 // левый поворот
        AVLNode* y = x->r; x->r = y->l; y->l = x;
        upd(x); upd(y); return y;
    }
    AVLNode* balance(AVLNode* n) {
        upd(n);
        int b = bf(n);
        if (b > 1) {
            if (bf(n->l) < 0) n->l = rotL(n->l);   // левый-правый
            return rotR(n);
        }
        if (b < -1) {
            if (bf(n->r) > 0) n->r = rotR(n->r);   // правый-левый
            return rotL(n);
        }
        return n;
    }

    AVLNode* ins(AVLNode* n, int k) {
        if (!n) return new AVLNode(k);
        if (k < n->key)      n->l = ins(n->l, k);
        else if (k > n->key) n->r = ins(n->r, k);
        else { n->cnt++; return n; }               // дубликат — увеличиваем счётчик
        return balance(n);
    }

    AVLNode* minNode(AVLNode* n) { while (n->l) n = n->l; return n; }

    AVLNode* del(AVLNode* n, int k) {
        if (!n) return nullptr;
        if (k < n->key)      n->l = del(n->l, k);
        else if (k > n->key) n->r = del(n->r, k);
        else {
            if (n->cnt > 1) { n->cnt--; return n; } // уменьшаем счётчик
            if (!n->l || !n->r) {
                AVLNode* t = n->l ? n->l : n->r;
                delete n; return t;
            }
            AVLNode* t = minNode(n->r);
            n->key = t->key; n->cnt = t->cnt;
            t->cnt = 1;
            n->r = del(n->r, t->key);
        }
        return balance(n);
    }

    bool find(AVLNode* n, int k) {
        while (n) {
            if (k == n->key) return true;
            n = k < n->key ? n->l : n->r;
        }
        return false;
    }

    void inorder(AVLNode* n, vector<int>& out, bool withCnt) {
        if (!n) return;
        inorder(n->l, out, withCnt);
        for (int i = 0; i < (withCnt ? n->cnt : 1); i++) out.push_back(n->key);
        inorder(n->r, out, withCnt);
    }

    void destroy(AVLNode* n) { if (n) { destroy(n->l); destroy(n->r); delete n; } }

    // Восстановление из отсортированного массива (вариант 14)
    AVLNode* buildSorted(const vector<int>& a, int lo, int hi) {
        if (lo > hi) return nullptr;
        int mid = (lo + hi) / 2;
        AVLNode* n = new AVLNode(a[mid]);
        n->l = buildSorted(a, lo, mid - 1);
        n->r = buildSorted(a, mid + 1, hi);
        upd(n);
        return n;
    }

public:
    ~AVL() { destroy(root); }
    void insert(int k) { root = ins(root, k); }
    void erase(int k)  { root = del(root, k); }
    bool search(int k) { return find(root, k); }

    // Восстановление AVL из отсортированного массива
    void fromSorted(const vector<int>& sorted) {
        destroy(root);
        root = buildSorted(sorted, 0, (int)sorted.size() - 1);
    }

    vector<pair<int,int>> all() {   // пары (ключ, частота)
        vector<pair<int,int>> res;
        function<void(AVLNode*)> walk = [&](AVLNode* n) {
            if (!n) return;
            walk(n->l); res.push_back({n->key, n->cnt}); walk(n->r);
        };
        walk(root);
        return res;
    }

    void print(AVLNode* n = nullptr, int lvl = 0) {
        if (!n) { if (lvl == 0 && !root) cout << "(пусто)\n"; return; }
        print(n->r, lvl + 1);
        cout << string(lvl * 2, ' ') << n->key << " (h=" << n->height
             << ", bf=" << bf(n) << ", cnt=" << n->cnt << ")\n";
        print(n->l, lvl + 1);
    }
    void show() { print(root); }
    AVLNode* getRoot() { return root; }
};

// TRIE (частотный словарь)
class Trie {
    struct Node {
        Node* ch[26] = {};
        int freq = 0;            // 0 = не конец слова, >0 = частота вхождений
        ~Node() { for (auto* p : ch) delete p; }
    };
    Node* root = new Node();

    Node* walk(const string& s) {
        Node* cur = root;
        for (char c : s) {
            if (c < 'a' || c > 'z') return nullptr;
            int i = c - 'a';
            if (!cur->ch[i]) return nullptr;
            cur = cur->ch[i];
        }
        return cur;
    }

    void collect(Node* n, string cur, vector<pair<string,int>>& out) {
        if (n->freq > 0) out.push_back({cur, n->freq});
        for (int i = 0; i < 26; i++)
            if (n->ch[i]) collect(n->ch[i], cur + char('a' + i), out);
    }

    bool isEmpty(Node* n) {
        for (auto* p : n->ch) if (p) return false;
        return true;
    }

    // Удаление слова (с очисткой неиспользуемых узлов)
    bool del(Node* n, const string& s, int idx) {
        if (idx == (int)s.size()) {
            if (n->freq == 0) return false;
            n->freq = 0;
            return isEmpty(n);
        }
        int i = s[idx] - 'a';
        if (!n->ch[i]) return false;
        if (del(n->ch[i], s, idx + 1)) {
            delete n->ch[i];
            n->ch[i] = nullptr;
            return n->freq == 0 && isEmpty(n);
        }
        return false;
    }

public:
    ~Trie() { delete root; }

    void insert(const string& w) {           // вставка с инкрементом частоты
        Node* cur = root;
        for (char c : w) {
            int i = c - 'a';
            if (!cur->ch[i]) cur->ch[i] = new Node();
            cur = cur->ch[i];
        }
        cur->freq++;
    }

    int count(const string& w) {             // частота слова (0 = нет)
        Node* n = walk(w);
        return n ? n->freq : 0;
    }

    bool search(const string& w) { return count(w) > 0; }

    void erase(const string& w) { del(root, w, 0); }

    vector<pair<string,int>> getAll() {      // все слова с частотами
        vector<pair<string,int>> r;
        collect(root, "", r);
        return r;
    }
};

// СРАВНЕНИЕ AVL и BST 
struct BSTNode {
    int key; BSTNode *l = nullptr, *r = nullptr;
    BSTNode(int k) : key(k) {}
};

class BST {
    BSTNode* root = nullptr;
    BSTNode* ins(BSTNode* n, int k) {
        if (!n) return new BSTNode(k);
        if (k < n->key) n->l = ins(n->l, k);
        else if (k > n->key) n->r = ins(n->r, k);
        return n;
    }
    bool find(BSTNode* n, int k) {
        while (n) { if (k == n->key) return true; n = k < n->key ? n->l : n->r; }
        return false;
    }
    void destroy(BSTNode* n) { if (n) { destroy(n->l); destroy(n->r); delete n; } }
public:
    ~BST() { destroy(root); }
    void insert(int k) { root = ins(root, k); }
    bool search(int k) { return find(root, k); }
};

template <class F>
double timeIt(F f) {
    auto t0 = Clock::now();
    f();
    return chrono::duration<double, milli>(Clock::now() - t0).count();
}

void compare(int N) {
    mt19937 rng(42);
    vector<int> randData(N), sortedData(N);
    for (int i = 0; i < N; i++) randData[i] = (int)(rng() % (N * 10));
    sortedData = randData;
    sort(sortedData.begin(), sortedData.end());

    auto bench = [&](const vector<int>& data, const string& name) {
        AVL avl; BST bst;
        double tA = timeIt([&] { for (int x : data) avl.insert(x); });
        double tB = timeIt([&] { for (int x : data) bst.insert(x); });
        double sA = timeIt([&] { for (int x : data) avl.search(x); });
        double sB = timeIt([&] { for (int x : data) bst.search(x); });
        cout << "  " << name << " N=" << N
             << "  AVL ins=" << tA << " ms, BST ins=" << tB << " ms"
             << "  |  AVL find=" << sA << " ms, BST find=" << sB << " ms\n";
    };
    bench(randData, "random");
    bench(sortedData, "sorted");
}

// main
int main() {
    cout << "===== 1. AVL-дерево (вставка, балансировка, поиск, удаление) =====\n";
    AVL avl;
    for (int x : {10, 20, 30, 40, 50, 25}) avl.insert(x);
    avl.show();
    cout << "search(30): " << (avl.search(30) ? "да" : "нет") << "\n";
    avl.erase(40);
    cout << "После удаления 40:\n"; avl.show();

    cout << "\n===== 2. Восстановление AVL из отсортированного массива (вариант 14) =====\n";
    vector<int> sorted = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    avl.fromSorted(sorted);
    cout << "AVL из {1..10}:\n"; avl.show();

    cout << "\n===== 3. Trie — частотный словарь (вариант 14) =====\n";
    Trie tr;
    vector<string> words = {"cat", "car", "dog", "cat", "cart", "cat", "dog", "catfish"};
    for (auto& w : words) tr.insert(w);
    cout << "Частоты:\n";
    for (auto& [w, f] : tr.getAll()) cout << "  " << w << " -> " << f << "\n";
    cout << "count(\"cat\") = " << tr.count("cat") << "\n";
    tr.erase("cat");
    cout << "После erase(\"cat\"): count = " << tr.count("cat") << "\n";
    cout << "Словарь после удаления:\n";
    for (auto& [w, f] : tr.getAll()) cout << "  " << w << " -> " << f << "\n";

    cout << "\n===== 4. Сравнение AVL vs BST =====\n";
    for (int N : {1000, 5000, 10000}) compare(N);

    return 0;
}
```
# Вывод
![alt text](image.png)

# Контрольные вопросы

## 1. AVL-дерево

### 2. Что такое AVL-дерево? В чём его отличие от обычного BST?
**AVL-дерево** — это самобалансирующееся бинарное дерево поиска. 
**Отличие:** В обычном BST высота может деградировать до $O(n)$ (вырождение в список). В AVL-дереве строго контролируется разница высот левого и правого поддеревьев, что гарантирует высоту $O(\log n)$ и, как следствие, стабильную сложность операций.

### 3. Что такое фактор баланса? Как он вычисляется?
**Фактор баланса (Balance Factor, BF)** — это метрика, показывающая разницу высот поддеревьев узла. 
**Формула:** $BF = Height(Left) - Height(Right)$ (в некоторых учебниках наоборот, суть не меняется). 
В AVL-дереве BF любого узла может принимать только три значения: **-1, 0 или 1**.

### 4. Какие существуют типы поворотов в AVL-дереве?
Существует 4 базовых типа поворотов для восстановления баланса:
1. **Правый поворот (LL / Right-Right)**
2. **Левый поворот (RR / Left-Left)**
3. **Левый-правый поворот (LR / Left-Right)**
4. **Правый-левый поворот (RL / Right-Left)**

### 5. Когда применяется правый поворот? Левый поворот?
*   **Правый поворот (LL-случай):** Применяется, когда $BF = 2$ (левое поддерево тяжелее) и $BF$ левого потомка $\ge 0$ (левый потомок также левее или сбалансирован).
*   **Левый поворот (RR-случай):** Применяется, когда $BF = -2$ (правое поддерево тяжелее) и $BF$ правого потомка $\le 0$ (правый потомок также правее или сбалансирован).

### 6. Когда применяется левый-правый поворот? Правый-левый?
Это двойные повороты для «зигзагообразных» случаев:
*   **Левый-правый (LR-случай):** $BF = 2$, но $BF$ левого потомка $< 0$ (левый потомок «тяготеет» вправо). Сначала делаем *левый* поворот для левого потомка, затем *правый* для корня.
*   **Правый-левый (RL-случай):** $BF = -2$, но $BF$ правого потомка $> 0$ (правый потомок «тяготеет» влево). Сначала делаем *правый* поворот для правого потомка, затем *левый* для корня.

### 7. Какова сложность операций в AVL-дереве?
Поиск, вставка и удаление выполняются строго за **$O(\log n)$** в худшем случае, так как высота дерева жёстко ограничена.

### 8. Почему AVL-дерево называется самобалансирующимся?
Потому что при любом изменении структуры (вставке или удалении) алгоритм автоматически проверяет факторы баланса и выполняет необходимые повороты, возвращая дереву свойство сбалансированности без участия пользователя.

### 9. Как часто происходит балансировка при вставке?
При вставке нового элемента требуется **не более одного** поворота (одинарного или двойного). Балансировка выполняется в самом нижнем несбалансированном узле-предке, после чего всё дерево выше него автоматически становится сбалансированным.

### 10. Чем AVL-дерево отличается от красно-чёрного дерева?
*   **Балансировка:** AVL более строгое (разница высот $\le 1$), красно-чёрное — менее строгое (высота $\le 2 \log(n+1)$).
*   **Производительность:** AVL быстрее при **поиске** (меньше высота). Красно-чёрное быстрее при частых **вставках/удалениях** (требует меньше поворотов).
*   **Хранение:** AVL хранит высоту/фактор баланса (целое число), красно-чёрное хранит всего 1 бит (цвет).

### 11. В каких случаях AVL-дерево эффективнее BST?
Когда приложение предполагает **чтение (поиск) данных гораздо чаще**, чем их изменение. Например, в словарях, кэшах или базах данных, где набор ключей формируется один раз, а затем только ищется.

---

## 2. Префиксное дерево (Trie)

### 13. Что такое Trie (префиксное дерево)? Для решения каких задач оно используется?
**Trie** — это упорядоченное дерево, где каждый узел хранит один символ, а путь от корня до узла представляет собой строку (префикс).
**Задачи:** Автодополнение (autocomplete), проверка орфографии, IP-маршрутизация (поиск по longest prefix match), поиск слов по маске, частотный анализ слов.

### 14. Какова сложность поиска в Trie? От чего она зависит?
Сложность поиска, вставки и удаления — **$O(L)$**, где $L$ — длина строки. 
**Важно:** Сложность **не зависит** от количества элементов $N$ в самом дереве (в отличие от BST или хеш-таблицы).

### 15. Какая структура данных эффективнее для строк: Trie или хеш-таблица?
*   **Хеш-таблица:** Лучше для простого точного поиска (в среднем $O(L)$), экономнее по памяти, лучше использует кэш процессора. Но не умеет искать по префиксам и деградирует до $O(N \cdot L)$ при коллизиях.
*   **Trie:** Гарантированно $O(L)$ в худшем случае. Незаменима для **поиска по префиксу**, лексикографической сортировки и избежания коллизий. Но требует значительно больше памяти.

### 16. Как реализовать автодополнение с помощью Trie?
1. Спускаемся по дереву, следуя символам введённого пользователем префикса.
2. Если дошли до конца префикса (узел найден), запускаем **обход в глубину (DFS)** от этого узла.
3. Собираем все пути, заканчивающиеся маркером «конец слова».
4. Возвращаем пользователю топ-$K$ вариантов (часто их предварительно сортируют по частоте использования).

### 17. Каковы недостатки Trie? Какой объём памяти он требует?
**Главный недостаток — высокое потребление памяти.** 
Каждый узел должен содержать указатели на всех возможных потомков (например, массив из 26 указателей для английского алфавита или сотни для Unicode). Даже если у узла только один потомок, память под остальные 25 пустых указателей всё равно резервируется (если не использовать оптимизации вроде сжатых триев / Radix tree). 
Объём памяти в худшем случае оценивается как $O(N \cdot L \cdot \Sigma)$, где $\Sigma$ — размер алфавита.