#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <algorithm>
#include <random>
#include <iomanip>
#include <map>

using namespace std;
using namespace std::chrono;

// AVL Tree
struct AVLNode {
    int key;
    AVLNode *left, *right;
    int height;
    AVLNode(int k) : key(k), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
    AVLNode* root = nullptr;
    
    int height(AVLNode* n) { return n ? n->height : 0; }
    int bf(AVLNode* n) { return n ? height(n->left) - height(n->right) : 0; }
    void updH(AVLNode* n) { if(n) n->height = 1 + max(height(n->left), height(n->right)); }
    
    AVLNode* rRot(AVLNode* y) {
        AVLNode* x = y->left, *T2 = x->right;
        x->right = y; y->left = T2;
        updH(y); updH(x);
        return x;
    }
    
    AVLNode* lRot(AVLNode* x) {
        AVLNode* y = x->right, *T2 = y->left;
        y->left = x; x->right = T2;
        updH(x); updH(y);
        return y;
    }
    
    AVLNode* balance(AVLNode* n) {
        if(!n) return nullptr;
        updH(n);
        int b = bf(n);
        if(b > 1) {
            if(bf(n->left) < 0) n->left = lRot(n->left);
            return rRot(n);
        }
        if(b < -1) {
            if(bf(n->right) > 0) n->right = rRot(n->right);
            return lRot(n);
        }
        return n;
    }
    
    AVLNode* insert(AVLNode* n, int k) {
        if(!n) return new AVLNode(k);
        if(k < n->key) n->left = insert(n->left, k);
        else if(k > n->key) n->right = insert(n->right, k);
        else return n;
        return balance(n);
    }
    
    AVLNode* minNode(AVLNode* n) {
        while(n->left) n = n->left;
        return n;
    }
    
    AVLNode* remove(AVLNode* n, int k) {
        if(!n) return nullptr;
        if(k < n->key) n->left = remove(n->left, k);
        else if(k > n->key) n->right = remove(n->right, k);
        else {
            if(!n->left || !n->right) {
                AVLNode* tmp = n->left ? n->left : n->right;
                delete n;
                return tmp;
            }
            AVLNode* tmp = minNode(n->right);
            n->key = tmp->key;
            n->right = remove(n->right, tmp->key);
        }
        return balance(n);
    }
    
    bool search(AVLNode* n, int k) {
        if(!n) return false;
        if(k == n->key) return true;
        return k < n->key ? search(n->left, k) : search(n->right, k);
    }
    
    void destroy(AVLNode* n) {
        if(!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }
    
    AVLNode* buildFromSorted(const vector<int>& arr, int l, int r) {
        if(l > r) return nullptr;
        int mid = (l + r) / 2;
        AVLNode* n = new AVLNode(arr[mid]);
        n->left = buildFromSorted(arr, l, mid - 1);
        n->right = buildFromSorted(arr, mid + 1, r);
        updH(n);
        return n;
    }
    
public:
    ~AVLTree() { destroy(root); }
    
    void insert(int k) { root = insert(root, k); }
    void remove(int k) { root = remove(root, k); }
    bool search(int k) { return search(root, k); }
    
    void buildFromSorted(const vector<int>& arr) {
        destroy(root);
        root = buildFromSorted(arr, 0, arr.size() - 1);
    }
    
    void print() {
        cout << "AVL Tree: ";
        printInOrder(root);
        cout << "\n";
    }
    
private:
    void printInOrder(AVLNode* n) {
        if(!n) return;
        printInOrder(n->left);
        cout << n->key << " ";
        printInOrder(n->right);
    }
};

// BST for comparison
struct BSTNode {
    int key;
    BSTNode *left, *right;
    BSTNode(int k) : key(k), left(nullptr), right(nullptr) {}
};

class BST {
    BSTNode* root = nullptr;
    
    BSTNode* insert(BSTNode* n, int k) {
        if(!n) return new BSTNode(k);
        if(k < n->key) n->left = insert(n->left, k);
        else if(k > n->key) n->right = insert(n->right, k);
        return n;
    }
    
    bool search(BSTNode* n, int k) {
        if(!n) return false;
        if(k == n->key) return true;
        return k < n->key ? search(n->left, k) : search(n->right, k);
    }
    
    void destroy(BSTNode* n) {
        if(!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }
    
public:
    ~BST() { destroy(root); }
    void insert(int k) { root = insert(root, k); }
    bool search(int k) { return search(root, k); }
};

// Trie with frequency
struct TrieNode {
    TrieNode* children[26] = {};
    bool isEnd = false;
    int freq = 0;
};

class Trie {
    TrieNode* root = new TrieNode();
    
    void destroy(TrieNode* n) {
        if(!n) return;
        for(int i = 0; i < 26; i++) destroy(n->children[i]);
        delete n;
    }
    
public:
    ~Trie() { destroy(root); }
    
    void insert(const string& word) {
        TrieNode* cur = root;
        for(char c : word) {
            int idx = c - 'a';
            if(!cur->children[idx]) cur->children[idx] = new TrieNode();
            cur = cur->children[idx];
        }
        cur->isEnd = true;
        cur->freq++;
    }
    
    bool search(const string& word) {
        TrieNode* cur = root;
        for(char c : word) {
            int idx = c - 'a';
            if(!cur->children[idx]) return false;
            cur = cur->children[idx];
        }
        return cur->isEnd;
    }
    
    bool remove(const string& word) {
        return removeHelper(root, word, 0);
    }
    
    int getFreq(const string& word) {
        TrieNode* cur = root;
        for(char c : word) {
            int idx = c - 'a';
            if(!cur->children[idx]) return 0;
            cur = cur->children[idx];
        }
        return cur->isEnd ? cur->freq : 0;
    }
    
    void printFrequencies() {
        cout << "Word frequencies:\n";
        printFreqHelper(root, "");
    }
    
private:
    bool removeHelper(TrieNode* cur, const string& word, int depth) {
        if(depth == word.length()) {
            if(!cur->isEnd) return false;
            cur->isEnd = false;
            cur->freq = 0;
            return true;
        }
        int idx = word[depth] - 'a';
        if(!cur->children[idx]) return false;
        bool removed = removeHelper(cur->children[idx], word, depth + 1);
        if(removed && !cur->children[idx]->isEnd && all_of(begin(cur->children[idx]->children), 
            end(cur->children[idx]->children), [](TrieNode* n){ return n == nullptr; })) {
            delete cur->children[idx];
            cur->children[idx] = nullptr;
        }
        return removed;
    }
    
    void printFreqHelper(TrieNode* n, string prefix) {
        if(!n) return;
        if(n->isEnd) cout << "  " << prefix << ": " << n->freq << "\n";
        for(int i = 0; i < 26; i++) {
            if(n->children[i]) printFreqHelper(n->children[i], prefix + char('a' + i));
        }
    }
};

// Performance comparison
void benchmark(int N, bool sorted) {
    vector<int> data(N);
    if(sorted) {
        for(int i = 0; i < N; i++) data[i] = i;
    } else {
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> dis(1, N * 10);
        for(int i = 0; i < N; i++) data[i] = dis(gen);
    }
    
    cout << "\n=== N = " << N << (sorted ? " (sorted)" : " (random)") << " ===\n";
    
    // AVL insert
    AVLTree avl;
    auto start = high_resolution_clock::now();
    for(int x : data) avl.insert(x);
    auto avlInsertTime = duration_cast<microseconds>(high_resolution_clock::now() - start).count();
    
    // AVL search
    start = high_resolution_clock::now();
    for(int x : data) avl.search(x);
    auto avlSearchTime = duration_cast<microseconds>(high_resolution_clock::now() - start).count();
    
    // BST insert
    BST bst;
    start = high_resolution_clock::now();
    for(int x : data) bst.insert(x);
    auto bstInsertTime = duration_cast<microseconds>(high_resolution_clock::now() - start).count();
    
    // BST search
    start = high_resolution_clock::now();
    for(int x : data) bst.search(x);
    auto bstSearchTime = duration_cast<microseconds>(high_resolution_clock::now() - start).count();
    
    cout << setw(15) << "Structure" << setw(15) << "Insert (μs)" << setw(15) << "Search (μs)\n";
    cout << setw(15) << "AVL" << setw(15) << avlInsertTime << setw(15) << avlSearchTime << "\n";
    cout << setw(15) << "BST" << setw(15) << bstInsertTime << setw(15) << bstSearchTime << "\n";
}

int main() {
    cout << "=== Task 14: AVL Tree + Trie ===\n\n";
    
    // AVL Tree demo
    cout << "--- AVL Tree Operations ---\n";
    AVLTree avl;
    avl.insert(30); avl.insert(20); avl.insert(40); avl.insert(10);
    avl.print();
    
    cout << "Search 20: " << (avl.search(20) ? "found" : "not found") << "\n";
    avl.remove(20);
    cout << "After removing 20: ";
    avl.print();
    
    // Build from sorted array
    vector<int> sorted = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    AVLTree avl2;
    avl2.buildFromSorted(sorted);
    cout << "Built from sorted array: ";
    avl2.print();
    
    // Trie demo
    cout << "\n--- Trie with Frequency ---\n";
    Trie trie;
    trie.insert("apple");
    trie.insert("apple");
    trie.insert("apple");
    trie.insert("banana");
    trie.insert("banana");
    trie.insert("cherry");
    
    trie.printFrequencies();
    
    cout << "Search 'apple': " << (trie.search("apple") ? "found" : "not found") << "\n";
    cout << "Frequency of 'apple': " << trie.getFreq("apple") << "\n";
    
    trie.remove("banana");
    cout << "After removing 'banana':\n";
    trie.printFrequencies();
    
    // Performance comparison
    cout << "\n--- Performance Comparison ---\n";
    benchmark(1000, false);
    benchmark(5000, false);
    benchmark(10000, false);
    benchmark(1000, true);
    benchmark(5000, true);
    benchmark(10000, true);
    
    return 0;
}