// ============================================================
// Cart.h  --  ZAINAB
// F4: Shopping cart. Items are kept in a LINKED LIST; "Undo last
//     cart action" uses a STACK implemented with an ARRAY.
// ============================================================
#pragma once
#include "Types.h"

class Cart {
    struct Node   { CartItem ci; Node* next; };
    struct Action { char type = 'A'; MenuItem item; int qty = 0; };   // 'A' = added, 'R' = removed
    static const int CAP = 50;

    Node* head = nullptr;
    Action undoStack[CAP];                  // array-based stack
    int top = -1;

    void push(const Action& a) {
        if (top == CAP - 1) {               // stack full: forget the oldest action
            for (int i = 1; i < CAP; i++) undoStack[i - 1] = undoStack[i];
            top--;
        }
        undoStack[++top] = a;
    }
    void rawAdd(const MenuItem& m, int qty) {
        for (Node* p = head; p; p = p->next)
            if (p->ci.item.id == m.id) { p->ci.qty += qty; return; }
        Node* n = new Node{CartItem{m, qty}, nullptr};
        if (!head) head = n;
        else { Node* p = head; while (p->next) p = p->next; p->next = n; }
    }
    void unlink(int id) {
        Node* prev = nullptr;
        for (Node* p = head; p; prev = p, p = p->next)
            if (p->ci.item.id == id) {
                if (prev) prev->next = p->next; else head = p->next;
                delete p; return;
            }
    }
    Node* find(int id) const {
        for (Node* p = head; p; p = p->next) if (p->ci.item.id == id) return p;
        return nullptr;
    }
    void freeList() {
        while (head) { Node* n = head->next; delete head; head = n; }
    }

public:
    Cart() {}
    ~Cart() { freeList(); }
    Cart(const Cart&) = delete;
    Cart& operator=(const Cart&) = delete;

    void addItem(MenuItem m, int qty) {
        if (qty <= 0) return;
        rawAdd(m, qty);
        push(Action{'A', m, qty});
    }
    bool removeItem(int id) {
        Node* n = find(id);
        if (!n) return false;
        push(Action{'R', n->ci.item, n->ci.qty});
        unlink(id);
        return true;
    }
    bool undo() {
        if (top < 0) return false;
        Action a = undoStack[top--];
        if (a.type == 'A') {                                // undo an add: take the quantity back
            Node* n = find(a.item.id);
            if (n) { n->ci.qty -= a.qty; if (n->ci.qty <= 0) unlink(a.item.id); }
        } else {                                            // undo a remove: put it back
            rawAdd(a.item, a.qty);
        }
        return true;
    }
    void display() const {
        if (!head) { cout << "\n  Your cart is empty.\n"; return; }
        cout << "\n  " << left << setw(6) << "ID" << setw(26) << "Item" << setw(6) << "Qty" << "Subtotal\n";
        cout << "  " << string(52, '-') << "\n";
        for (Node* p = head; p; p = p->next)
            cout << "  " << left << setw(6) << p->ci.item.id << setw(26) << p->ci.item.name
                 << setw(6) << p->ci.qty << money(p->ci.item.price * p->ci.qty) << "\n";
        cout << "  " << string(52, '-') << "\n  Items total: " << money(total()) << "\n";
    }
    double total() const {
        double t = 0;
        for (Node* p = head; p; p = p->next) t += p->ci.item.price * p->ci.qty;
        return t;
    }
    bool isEmpty() const { return head == nullptr; }
    vector<CartItem> items() const {
        vector<CartItem> v;
        for (Node* p = head; p; p = p->next) v.push_back(p->ci);
        return v;
    }
    void clear() { freeList(); top = -1; }
};
