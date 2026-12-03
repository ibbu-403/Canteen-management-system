// ============================================================
// Menu.h  --  IBRAHEEM
// F2: Menu management with a BINARY SEARCH TREE (keyed by item name),
//     RECURSION (insert / delete / in-order traversal), FILE HANDLING.
// F3: Search (BST by name, HASH MAP by ID) and SORTING
//     (Merge Sort and Bubble Sort on arrays) with execution timing.
// ============================================================
#pragma once
#include <fstream>
#include "Types.h"
#include "Timer.h"

class MenuTree {
    struct Node  { MenuItem item; Node* left; Node* right; };
    struct HNode { MenuItem item; HNode* next; };
    static const int HSIZE = 31;

    Node* root = nullptr;
    HNode* table[HSIZE];          // hash map: item ID -> item
    int count = 0;

    // ---------- BST helpers (recursive) ----------
    Node* insertNode(Node* n, const MenuItem& m) {
        if (!n) return new Node{m, nullptr, nullptr};
        if (toLower(m.name) < toLower(n->item.name)) n->left = insertNode(n->left, m);
        else                                         n->right = insertNode(n->right, m);
        return n;
    }
    Node* removeNode(Node* n, const string& key) {
        if (!n) return nullptr;
        string k = toLower(n->item.name);
        if (key < k) n->left = removeNode(n->left, key);
        else if (key > k) n->right = removeNode(n->right, key);
        else {
            if (!n->left)  { Node* r = n->right; delete n; return r; }
            if (!n->right) { Node* l = n->left;  delete n; return l; }
            Node* s = n->right;                     // in-order successor
            while (s->left) s = s->left;
            n->item = s->item;
            n->right = removeNode(n->right, toLower(s->item.name));
        }
        return n;
    }
    void inorder(Node* n, vector<MenuItem>& out) const {
        if (!n) return;
        inorder(n->left, out); out.push_back(n->item); inorder(n->right, out);
    }
    void printInorder(Node* n) const {
        if (!n) return;
        printInorder(n->left); printItem(n->item); printInorder(n->right);
    }
    void prefixRec(Node* n, const string& pre, vector<MenuItem>& out) const {
        if (!n) return;
        prefixRec(n->left, pre, out);
        if (toLower(n->item.name).compare(0, pre.size(), pre) == 0) out.push_back(n->item);
        prefixRec(n->right, pre, out);
    }
    void destroy(Node* n) { if (!n) return; destroy(n->left); destroy(n->right); delete n; }

    // ---------- hash map helpers ----------
    int hashOf(int id) const { return id % HSIZE; }
    HNode* hFind(int id) const {
        for (HNode* p = table[hashOf(id)]; p; p = p->next) if (p->item.id == id) return p;
        return nullptr;
    }
    void hRemove(int id) {
        int h = hashOf(id); HNode* prev = nullptr;
        for (HNode* p = table[h]; p; prev = p, p = p->next)
            if (p->item.id == id) {
                if (prev) prev->next = p->next; else table[h] = p->next;
                delete p; return;
            }
    }
    void clearAll() {
        destroy(root); root = nullptr;
        for (int i = 0; i < HSIZE; i++) {
            HNode* p = table[i];
            while (p) { HNode* n = p->next; delete p; p = n; }
            table[i] = nullptr;
        }
        count = 0;
    }

    // ---------- sorting helpers ----------
    static bool lessThan(const MenuItem& a, const MenuItem& b, char by) {
        if (by == 'p') return a.price < b.price;
        return toLower(a.name) < toLower(b.name);
    }
    static void mergeRec(vector<MenuItem>& v, vector<MenuItem>& tmp, int l, int r, char by) {
        if (l >= r) return;
        int m = (l + r) / 2;
        mergeRec(v, tmp, l, m, by);
        mergeRec(v, tmp, m + 1, r, by);
        int i = l, j = m + 1, k = l;
        while (i <= m && j <= r) tmp[k++] = lessThan(v[j], v[i], by) ? v[j++] : v[i++];
        while (i <= m) tmp[k++] = v[i++];
        while (j <= r) tmp[k++] = v[j++];
        for (int x = l; x <= r; x++) v[x] = tmp[x];
    }

public:
    MenuTree() { for (int i = 0; i < HSIZE; i++) table[i] = nullptr; }
    ~MenuTree() { clearAll(); }
    MenuTree(const MenuTree&) = delete;
    MenuTree& operator=(const MenuTree&) = delete;

    static void printHeader() {
        cout << "\n  " << left << setw(6) << "ID" << setw(26) << "Name" << setw(16) << "Category" << "Price\n";
        cout << "  " << string(60, '-') << "\n";
    }
    static void printItem(const MenuItem& m) {
        cout << "  " << left << setw(6) << m.id << setw(26) << m.name << setw(16) << m.category << money(m.price) << "\n";
    }

    // ---------- F2: menu management ----------
    bool addItem(MenuItem m) {
        if (m.id <= 0 || m.name.empty() || m.price < 0) return false;
        if (hFind(m.id) || searchByName(m.name)) return false;      // unique ID and unique name
        root = insertNode(root, m);
        int h = hashOf(m.id);
        table[h] = new HNode{m, table[h]};
        count++;
        return true;
    }
    bool editItem(int id, MenuItem m) {
        HNode* h = hFind(id);
        if (!h || m.name.empty() || m.price < 0) return false;
        m.id = id;
        string oldKey = toLower(h->item.name), newKey = toLower(m.name);
        if (newKey != oldKey && searchByName(m.name)) return false; // new name already used
        root = removeNode(root, oldKey);
        root = insertNode(root, m);
        h->item = m;
        return true;
    }
    bool deleteItem(int id) {
        HNode* h = hFind(id);
        if (!h) return false;
        root = removeNode(root, toLower(h->item.name));
        hRemove(id);
        count--;
        return true;
    }
    int size() const { return count; }
    int nextId() const {
        int mx = 0;
        for (int i = 0; i < HSIZE; i++)
            for (HNode* p = table[i]; p; p = p->next) if (p->item.id > mx) mx = p->item.id;
        return mx + 1;
    }
    void display() const {
        if (!root) { cout << "\n  The menu is empty.\n"; return; }
        printHeader();
        printInorder(root);                     // recursive in-order = sorted by name
    }

    // ---------- F3: searching ----------
    MenuItem* searchByName(const string& name) {          // BST search O(log n) average
        string key = toLower(name);
        Node* n = root;
        while (n) {
            string k = toLower(n->item.name);
            if (key == k) return &n->item;
            n = (key < k) ? n->left : n->right;
        }
        return nullptr;
    }
    MenuItem* searchById(int id) {                        // hash lookup O(1) average
        HNode* h = hFind(id);
        return h ? &h->item : nullptr;
    }
    vector<MenuItem> searchPrefix(const string& prefix) const {   // autocomplete-style search
        vector<MenuItem> out;
        prefixRec(root, toLower(prefix), out);
        return out;
    }

    // ---------- F3: sorting ----------
    vector<MenuItem> toVector() const { vector<MenuItem> v; inorder(root, v); return v; }
    static void mergeSort(vector<MenuItem>& v, char by) {          // O(n log n)
        if (v.size() < 2) return;
        vector<MenuItem> tmp(v.size());
        mergeRec(v, tmp, 0, (int)v.size() - 1, by);
    }
    static void bubbleSort(vector<MenuItem>& v, char by) {         // O(n^2)
        int n = (int)v.size();
        for (int i = 0; i < n - 1; i++) {
            bool swapped = false;
            for (int j = 0; j < n - 1 - i; j++)
                if (lessThan(v[j + 1], v[j], by)) { swap(v[j], v[j + 1]); swapped = true; }
            if (!swapped) break;
        }
    }
    void displaySorted(char by, bool useMerge) {          // by: 'p' = price, 'n' = name
        if (!root) { cout << "\n  The menu is empty.\n"; return; }
        vector<MenuItem> v = toVector();
        Timer t; t.start();
        if (useMerge) mergeSort(v, by); else bubbleSort(v, by);
        double ms = t.stopMs();
        printHeader();
        for (const MenuItem& m : v) printItem(m);
        ostringstream t4; t4 << fixed << setprecision(4) << ms;      // local stream: cout formatting stays untouched
        cout << "\n  Sorted by " << (by == 'p' ? "price" : "name") << " using "
             << (useMerge ? "Merge Sort" : "Bubble Sort") << " in " << t4.str() << " ms\n";
    }

    // ---------- files ----------
    void save() {
        ofstream f("data/menu.txt");
        if (!f) { cout << "  (Could not save menu. Run the program from the project folder.)\n"; return; }
        for (const MenuItem& m : toVector())
            f << m.id << "|" << m.name << "|" << m.category << "|" << m.price << "\n";
    }
    void load() {
        clearAll();
        ifstream f("data/menu.txt");
        string line;
        while (f && getline(f, line)) {
            vector<string> p = split(line, '|');
            if (p.size() != 4) continue;
            try { addItem(MenuItem{stoi(p[0]), p[1], p[2], stod(p[3])}); } catch (...) {}
        }
    }
};
