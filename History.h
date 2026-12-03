// ============================================================
// History.h  --  IBRAHEEM
// F8: Completed orders. Uses a STACK (linked list, top = most recent
//     order) and FILE HANDLING (data/orders.log).
// ============================================================
#pragma once
#include <fstream>
#include <algorithm>
#include "Types.h"

class History {
    struct Node { Order o; Node* next; };
    Node* top = nullptr;
    int count = 0;

    void push(const Order& o) { top = new Node{o, top}; count++; }
    void clearAll() {
        while (top) { Node* n = top->next; delete top; top = n; }
        count = 0;
    }
    // one order per line:  id|customer|location|total|status|n|(itemId|name|category|price|qty) x n
    static string encode(const Order& o) {
        ostringstream s;
        s << o.id << "|" << o.customerId << "|" << o.location << "|" << o.total << "|"
          << o.status << "|" << o.items.size();
        for (const CartItem& c : o.items)
            s << "|" << c.item.id << "|" << c.item.name << "|" << c.item.category
              << "|" << c.item.price << "|" << c.qty;
        return s.str();
    }
    static bool decode(const string& line, Order& o) {
        vector<string> p = split(line, '|');
        try {
            if (p.size() < 6) return false;
            o = Order();
            o.id = stoi(p[0]); o.customerId = p[1]; o.location = p[2];
            o.total = stod(p[3]); o.status = p[4];
            size_t n = (size_t)stoi(p[5]);
            if (p.size() != 6 + 5 * n) return false;
            for (size_t i = 0; i < n; i++) {
                size_t b = 6 + 5 * i;
                CartItem c;
                c.item = MenuItem{stoi(p[b]), p[b + 1], p[b + 2], stod(p[b + 3])};
                c.qty = stoi(p[b + 4]);
                o.items.push_back(c);
            }
            return true;
        } catch (...) { return false; }
    }

public:
    History() {}
    ~History() { clearAll(); }
    History(const History&) = delete;
    History& operator=(const History&) = delete;

    void addOrder(Order o) {
        push(o);
        ofstream f("data/orders.log", ios::app);        // written immediately, nothing is lost
        if (f) f << encode(o) << "\n";
    }
    void showForCustomer(string customerId) {           // walks the stack from the top: newest first
        bool any = false;
        cout << "\n  --- Your past orders (most recent first) ---\n";
        for (Node* p = top; p; p = p->next)
            if (p->o.customerId == customerId) { printOrder(p->o); any = true; }
        if (!any) cout << "  You have no completed orders yet.\n";
    }
    void showAll() {
        cout << "\n  --- All completed orders (most recent first) ---\n";
        if (!top) { cout << "  No orders logged yet.\n"; return; }
        for (Node* p = top; p; p = p->next) printOrder(p->o);
        cout << "\n  Orders completed: " << count << "\n";
    }
    double totalSales() {
        double sum = 0;
        for (Node* p = top; p; p = p->next) sum += p->o.total;
        return sum;
    }
    bool findOrder(int id, Order& out) {
        for (Node* p = top; p; p = p->next) if (p->o.id == id) { out = p->o; return true; }
        return false;
    }
    int maxOrderId() {
        int mx = 0;
        for (Node* p = top; p; p = p->next) if (p->o.id > mx) mx = p->o.id;
        return mx;
    }

    void save() {                                       // rewrites the whole log (oldest first)
        ofstream f("data/orders.log", ios::trunc);
        if (!f) return;
        vector<const Order*> v;
        for (Node* p = top; p; p = p->next) v.push_back(&p->o);
        reverse(v.begin(), v.end());
        for (const Order* o : v) f << encode(*o) << "\n";
    }
    void load() {
        clearAll();
        ifstream f("data/orders.log");
        string line; Order o;
        while (f && getline(f, line)) if (decode(line, o)) push(o);
    }
};
