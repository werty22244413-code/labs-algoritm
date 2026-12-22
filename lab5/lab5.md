# Лабораторная работа №5

**Студент:** Черников Роман Сергеевич  
**Группа:** ПИЖ-6-о-25-1  
**Дисциплина:** Алгоритмы и структуры данных  
**Вариант:** 14  
**Уровень:** Продвинутый

---

## Цель работы

1. Реализовать основные линейные структуры данных: стек,
очередь, дек и приоритетную очередь
2. Освоить принципы LIFO (стек) и FIFO (очередь)
3. Научиться реализовывать эти структуры на основе
динамического массива и связного списка
4. Изучить применение стека для решения задач (проверка скобок,
обратная польская запись)
5. Реализовать приоритетную очередь на основе кучи (heap)

## Код программы

```cpp
#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

// 1. СТЕК: два стека в одном массиве
template <typename T>
class TwoStacks {
    T* data;
    int cap, top1, top2; // top1 растёт вправо, top2 — влево
public:
    TwoStacks(int c = 10) : cap(c), top1(-1), top2(c) { data = new T[cap]; }
    ~TwoStacks() { delete[] data; }

    void push1(const T& v) {
        if (top1 + 1 == top2) throw overflow_error("Stack1 overflow");
        data[++top1] = v;
    }
    void push2(const T& v) {
        if (top1 + 1 == top2) throw overflow_error("Stack2 overflow");
        data[--top2] = v;
    }
    T pop1() {
        if (top1 == -1) throw underflow_error("Stack1 empty");
        return data[top1--];
    }
    T pop2() {
        if (top2 == cap) throw underflow_error("Stack2 empty");
        return data[top2++];
    }
    T top1v() const { if (top1 == -1) throw underflow_error("Stack1 empty"); return data[top1]; }
    T top2v() const { if (top2 == cap) throw underflow_error("Stack2 empty"); return data[top2]; }
    int size1() const { return top1 + 1; }
    int size2() const { return cap - top2; }
};

// 2. ОЧЕРЕДЬ: reverse() 
template <typename T>
class Queue {
    T* data; int cap, front, rear, count;
    void resize() {
        int nc = cap * 2; T* nd = new T[nc];
        for (int i = 0; i < count; i++) nd[i] = data[(front + i) % cap];
        delete[] data; data = nd; cap = nc; front = 0; rear = count;
    }
public:
    Queue(int c = 8) : cap(c), front(0), rear(0), count(0) { data = new T[cap]; }
    ~Queue() { delete[] data; }

    void enqueue(const T& v) {
        if (count == cap) resize();
        data[rear] = v; rear = (rear + 1) % cap; count++;
    }
    T dequeue() {
        if (count == 0) throw underflow_error("Queue empty");
        T v = data[front]; front = (front + 1) % cap; count--; return v;
    }
    T frontV() const { if (count == 0) throw underflow_error("Queue empty"); return data[front]; }
    bool isEmpty() const { return count == 0; }

    // Разворот очереди через рекурсию (без доп. контейнера)
    void reverse() {
        if (isEmpty()) return;
        T x = dequeue();
        reverse();
        enqueue(x);
    }
};

// 3. ДЕК: сумма за O(1) 
template <typename T>
class Deque {
    struct Node { T data; Node *prev, *next; Node(const T& v):data(v),prev(nullptr),next(nullptr){} };
    Node *head, *tail; int cnt; T sum;
public:
    Deque() : head(nullptr), tail(nullptr), cnt(0), sum(0) {}
    ~Deque() { while (head) { Node* t = head; head = head->next; delete t; } }

    void push_front(const T& v) {
        Node* n = new Node(v);
        if (!head) head = tail = n;
        else { n->next = head; head->prev = n; head = n; }
        cnt++; sum += v;
    }
    void push_back(const T& v) {
        Node* n = new Node(v);
        if (!tail) head = tail = n;
        else { tail->next = n; n->prev = tail; tail = n; }
        cnt++; sum += v;
    }
    T pop_front() {
        if (!head) throw underflow_error("Deque empty");
        Node* t = head; T v = t->data;
        head = head->next;
        if (head) head->prev = nullptr; else tail = nullptr;
        delete t; cnt--; sum -= v; return v;
    }
    T pop_back() {
        if (!tail) throw underflow_error("Deque empty");
        Node* t = tail; T v = t->data;
        tail = tail->prev;
        if (tail) tail->next = nullptr; else head = nullptr;
        delete t; cnt--; sum -= v; return v;
    }
    T getSum() const { return sum; }   // O(1)
    bool isEmpty() const { return cnt == 0; }
    int size() const { return cnt; }
};

//4.ПРИОРИТЕТНАЯ ОЧЕРЕДЬ с компаратором
template <typename T, typename Compare = less<T>>
class PriorityQueue {
    T* heap; int cnt, cap; Compare cmp;
    void resize() {
        int nc = cap * 2; T* nh = new T[nc];
        for (int i = 0; i < cnt; i++) nh[i] = heap[i];
        delete[] heap; heap = nh; cap = nc;
    }
    void up(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;
            if (cmp(heap[p], heap[i])) swap(heap[p], heap[i]), i = p;
            else break;
        }
    }
    void down(int i) {
        while (true) {
            int l = 2*i+1, r = 2*i+2, b = i;
            if (l < cnt && cmp(heap[b], heap[l])) b = l;
            if (r < cnt && cmp(heap[b], heap[r])) b = r;
            if (b == i) break;
            swap(heap[i], heap[b]); i = b;
        }
    }
public:
    PriorityQueue(int c = 8) : cap(c), cnt(0) { heap = new T[cap]; }
    ~PriorityQueue() { delete[] heap; }

    void push(const T& v) {
        if (cnt == cap) resize();
        heap[cnt] = v; up(cnt++);
    }
    T pop() {
        if (!cnt) throw underflow_error("PQ empty");
        T top = heap[0]; heap[0] = heap[--cnt]; down(0); return top;
    }
    T top() const { if (!cnt) throw underflow_error("PQ empty"); return heap[0]; }
    bool isEmpty() const { return cnt == 0; }
};

//ДЕМОНСТРАЦИЯ 
struct Task { int priority; string name; };
// Компаратор: задача с большим priority — "больше"
struct TaskCmp { bool operator()(const Task& a, const Task& b) const { return a.priority < b.priority; } };

int main() {
    cout << "=== 1. TwoStacks (два стека в одном массиве) ===\n";
    TwoStacks<int> ts(6);
    ts.push1(1); ts.push1(2); ts.push1(3);
    ts.push2(10); ts.push2(20); ts.push2(30);
    cout << "Stack1: "; while (ts.size1()) cout << ts.pop1() << " ";
    cout << "\nStack2: "; while (ts.size2()) cout << ts.pop2() << " ";
    cout << "\n\n";

    cout << "=== 2. Queue reverse() ===\n";
    Queue<int> q;
    for (int i = 1; i <= 5; i++) q.enqueue(i);
    cout << "Before: 1 2 3 4 5\nAfter:  ";
    q.reverse();
    while (!q.isEmpty()) cout << q.dequeue() << " ";
    cout << "\n\n";

    cout << "=== 3. Deque with sum O(1) ===\n";
    Deque<int> dq;
    dq.push_back(5); dq.push_back(10); dq.push_front(1);
    cout << "size=" << dq.size() << " sum=" << dq.getSum() << "\n";
    cout << "pop_front=" << dq.pop_front() << " sum=" << dq.getSum() << "\n";
    cout << "pop_back="  << dq.pop_back()  << " sum=" << dq.getSum() << "\n\n";

    cout << "=== 4. PriorityQueue for user type (Task) ===\n";
    PriorityQueue<Task, TaskCmp> pq;
    pq.push({2, "send email"});
    pq.push({5, "fix bug"});
    pq.push({1, "read docs"});
    pq.push({3, "code review"});
    while (!pq.isEmpty()) { Task t = pq.pop(); cout << "[" << t.priority << "] " << t.name << "\n"; }

    return 0;
}
```
## Вывод
![alt text](image.png)

# Ответы на контрольные вопросы

### 1. В чём заключается принцип работы стека (LIFO)?
**LIFO (Last In, First Out)** — «последним пришёл, первым вышел». Элементы добавляются и извлекаются только с одного конца, называемого вершиной (top). Последний добавленный элемент будет первым извлечённым.

### 2. В чём заключается принцип работы очереди (FIFO)?
**FIFO (First In, First Out)** — «первым пришёл, первым вышел». Элементы добавляются в конец очереди (хвост/tail), а извлекаются из её начала (голова/head). Первый добавленный элемент первым и покидает очередь.

### 3. Чем дек отличается от обычной очереди?
**Дек (двухсторонняя очередь)** позволяет добавлять и удалять элементы **с обоих концов** (и с головы, и с хвоста). Обычная очередь строго ограничена: вставка только в хвост, удаление только из головы.

### 4. Что такое приоритетная очередь? Где она применяется?
Это абстрактный тип данных, где каждый элемент имеет приоритет. Извлекается не тот элемент, что был добавлен первым, а тот, у которого **наивысший (или наименьший) приоритет**. 
**Применение:** планировщики задач ОС, алгоритмы на графах (Дейкстра, Прима), обработка прерываний, алгоритмы сжатия (Хаффман).

### 5. Как реализовать стек на основе динамического массива?
Используются массив и переменная `top` (индекс вершины, изначально 0 или -1). 
*   **Push:** если массив заполнен, увеличивается его размер (обычно в 2 раза). Элемент записывается на позицию `top`, затем `top` инкрементируется.
*   **Pop:** `top` декрементируется, возвращается элемент по старому индексу.

### 6. Как реализовать очередь на основе кольцевого буфера?
Используется массив фиксированного размера и два указателя: `head` (голова) и `tail` (хвост). При движении указателей используется операция взятия по модулю: `(index + 1) % capacity`. Это позволяет указателям «зацикливаться» и повторно использовать освобождённые ячейки. Чтобы отличать пустую очередь от полной, либо хранят текущий `size`, либо оставляют одну ячейку всегда пустой.

### 7. Почему приоритетную очередь обычно реализуют на куче?
Куча (чаще всего двоичная) обеспечивает оптимальный баланс времени и памяти. Она позволяет выполнять вставку за $O(\log n)$ и извлечение экстремума за $O(\log n)$, при этом занимая ровно $O(n)$ памяти (в отличие от связных списков) и не требуя сдвига элементов (в отличие от отсортированных массивов).

### 8. Какова сложность операций push и pop в стеке?
*   **Амортизированная (в среднем):** $O(1)$.
*   **В худшем случае:** $O(n)$ — только в момент, когда происходит ресайз (увеличение размера) динамического массива. Если стек реализован на связном списке, сложность всегда строго $O(1)$.

### 9. Какова сложность операций enqueue и dequeue в очереди?
**$O(1)$**. При правильной реализации (кольцевой буфер или связный список с указателями на голову и хвост) обе операции выполняются за константное время без необходимости сдвига элементов.

### 10. Какова сложность операций в приоритетной очереди? Почему?
*   **Вставка (push):** $O(\log n)$
*   **Извлечение (pop):** $O(\log n)$
*   **Просмотр вершины (peek):** $O(1)$
**Почему:** При вставке или удалении необходимо восстанавливать свойство кучи (просеивание вверх или вниз). Этот процесс требует прохода по высоте дерева, которая для двоичной кучи равна $\log_2 n$.

### 11. Как проверить правильность расстановки скобок с помощью стека?
Итерируемся по строке:
1. Если встречаем открывающую скобку `(`, `[`, `{` — пушим её в стек.
2. Если закрывающую `)`, `]`, `}` — проверяем, не пуст ли стек. Если пуст, значит скобка лишняя (ошибка). Если нет, извлекаем из стека и проверяем, является ли она парной к текущей.
3. В конце обхода стек должен быть **строго пуст**.

### 12. Как реализовать очередь на двух стеках? Какова сложность?
Используются два стека: `in_stack` (для добавления) и `out_stack` (для удаления).
*   **Enqueue:** просто пушим элемент в `in_stack`.
*   **Dequeue:** если `out_stack` пуст, перекладываем в него все элементы из `in_stack` (при этом их порядок инвертируется). Затем делаем pop из `out_stack`.
**Сложность:** *Амортизированная* $O(1)$ для обеих операций (каждый элемент перекладывается из стека в стек не более одного раза).

### 13. Как реализовать дек на основе двусвязного списка?
Создаётся двусвязный список с фиктивными (dummy) узлами `head` и `tail` (для упрощения граничных условий). 
*   Добавление/удаление с головы работает с узлом `head.next`.
*   Добавление/удаление с хвоста работает с узлом `tail.prev`.
Все операции выполняются за $O(1)$ за счёт наличия указателей `prev` и `next`.

### 14. Как реализовать дек на основе кольцевого буфера?
Аналогично обычной очереди на кольцевом буфере, но указатели `head` и `tail` могут двигаться в обе стороны. При сдвиге назад используется формула: `(index - 1 + capacity) % capacity`. Это позволяет добавлять/удалять элементы как в начало, так и в конец массива.

### 15. Как реализовать стек с поддержкой получения минимума за O(1)?
Классический способ — использовать **два стека**:
1. **Основной стек** хранит все значения.
2. **Стек минимумов** хранит текущий минимум. При `push(x)` в основной стек, в стек минимумов пушим `min(x, стек_минимумов.top())`. При `pop` извлекаем из обоих стеков одновременно. `getMin()` просто возвращает вершину стека минимумов.
*Оптимизация памяти:* можно использовать один стек, но хранить в нём пары `(значение, текущий_минимум)`.