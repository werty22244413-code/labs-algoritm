#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Node {
    int data; Node* left; Node* right;
    Node(int v) : data(v), left(nullptr), right(nullptr) {}
};

class BST {
    Node* root = nullptr;

    Node* insert(Node* n, int k) {
        if (!n) return new Node(k);
        if (k < n->data) n->left = insert(n->left, k);
        else if (k > n->data) n->right = insert(n->right, k);
        return n;
    }
    Node* search(Node* n, int k) {
        if (!n || n->data == k) return n;
        return k < n->data ? search(n->left, k) : search(n->right, k);
    }
    Node* findMin(Node* n) { while (n && n->left) n = n->left; return n; }
    Node* remove(Node* n, int k) {
        if (!n) return nullptr;
        if (k < n->data) n->left = remove(n->left, k);
        else if (k > n->data) n->right = remove(n->right, k);
        else {
            if (!n->left)  { Node* r = n->right; delete n; return r; }
            if (!n->right) { Node* l = n->left;  delete n; return l; }
            Node* m = findMin(n->right);
            n->data = m->data;
            n->right = remove(n->right, m->data);
        }
        return n;
    }
    void inOrder(Node* n, vector<int>& v) {
        if (!n) return;
        inOrder(n->left, v); v.push_back(n->data); inOrder(n->right, v);
    }
    void destroy(Node* n) { if (n) { destroy(n->left); destroy(n->right); delete n; } }

public:
    ~BST() { destroy(root); }

    void insert(int k) { root = insert(root, k); }
    bool search(int k) { return search(root, k) != nullptr; }
    void remove(int k) { root = remove(root, k); }

    vector<int> inOrder() { vector<int> v; inOrder(root, v); return v; }
    void print() {
        for (int x : inOrder()) cout << x << " ";
        cout << "\n";
    }

    // Объединение двух BST: собираем все ключи и вставляем заново
    static BST merge(const BST& a, const BST& b) {
        vector<int> va = const_cast<BST&>(a).inOrder();
        vector<int> vb = const_cast<BST&>(b).inOrder();
        BST r;
        for (int x : va) r.insert(x);
        for (int x : vb) r.insert(x);
        return r;
    }
};

int main() {
    BST a, b;
    for (int x : {50, 30, 70, 20, 40, 60, 80}) a.insert(x);
    for (int x : {45, 25, 65, 35, 55, 75, 10}) b.insert(x);

    cout << "BST A: "; a.print();
    cout << "BST B: "; b.print();

    cout << "Поиск 40 в A: " << (a.search(40) ? "найден" : "не найден") << "\n";
    cout << "Поиск 99 в A: " << (a.search(99) ? "найден" : "не найден") << "\n";

    a.remove(30);
    cout << "A после удаления 30: "; a.print();

    BST c = BST::merge(a, b);
    cout << "Объединённый BST: "; c.print();
    return 0;
}