// ============================================================
// Orders.h  --  ZAINAB
// F5: Pending orders in a QUEUE (linked list, first-in first-out).
// F6: Active orders (being prepared / delivered) in a LINKED LIST.
// ============================================================
#pragma once
#include "Types.h"
#include "Cart.h"

class OrderQueue {
    struct Node { Order o; Node* next; };
    Node* front = nullptr;
    Node* rear = nullptr;
    int count = 0;
    static inline int nextId = 1;

public:
    OrderQueue() {}
    ~OrderQueue() { while (front) { Node* n = front->next; delete front; front = n; } }
    OrderQueue(const OrderQueue&) = delete;
    OrderQueue& operator=(const OrderQueue&) = delete;

    static void setNextId(int id) { nextId = id; }

    // Turns the cart into an order and enqueues it. Returns the order ID, or -1 if the cart is empty.
    int placeOrder(string customerId, Cart& cart, string location, double deliveryCharge = 0) {
        if (cart.isEmpty()) return -1;
        Order o;
        o.id = nextId++;
        o.customerId = customerId;
        o.items = cart.items();
        o.total = cart.total() + deliveryCharge;
        o.location = location;
        o.status = "Pending";
        Node* n = new Node{o, nullptr};                     // enqueue at the rear
        if (rear) rear->next = n; else front = n;
        rear = n;
        count++;
        cart.clear();
        return o.id;
    }
    Order* peek() { return front ? &front->o : nullptr; }
    bool processNext(Order& out) {                          // dequeue from the front
        if (!front) return false;
        Node* n = front;
        out = n->o;
        front = n->next;
        if (!front) rear = nullptr;
        delete n; count--;
        return true;
    }
    Order* find(int id) {
        for (Node* p = front; p; p = p->next) if (p->o.id == id) return &p->o;
        return nullptr;
    }
    int size() const { return count; }
    void display() const {
        cout << "\n  --- Pending orders (first in line at the top) ---\n";
        if (!front) { cout << "  No pending orders.\n"; return; }
        int pos = 1;
        for (Node* p = front; p; p = p->next, pos++) {
            cout << "  [" << pos << "] ";
            printOrder(p->o);
        }
        cout << "\n  Orders waiting: " << count << "\n";
    }
};

class ActiveOrders {
    struct Node { Order o; Node* next; };
    Node* head = nullptr;
    int count = 0;

public:
    ActiveOrders() {}
    ~ActiveOrders() { while (head) { Node* n = head->next; delete head; head = n; } }
    ActiveOrders(const ActiveOrders&) = delete;
    ActiveOrders& operator=(const ActiveOrders&) = delete;

    void add(Order o) {
        Node* n = new Node{o, nullptr};
        if (!head) head = n;
        else { Node* p = head; while (p->next) p = p->next; p->next = n; }
        count++;
    }
    Order* find(int id) {
        for (Node* p = head; p; p = p->next) if (p->o.id == id) return &p->o;
        return nullptr;
    }
    bool updateStatus(int id, string status) {
        Order* o = find(id);
        if (!o) return false;
        o->status = status;
        return true;
    }
    bool remove(int id) {                                   // call find() first if you need the order
        Node* prev = nullptr;
        for (Node* p = head; p; prev = p, p = p->next)
            if (p->o.id == id) {
                if (prev) prev->next = p->next; else head = p->next;
                delete p; count--;
                return true;
            }
        return false;
    }
    int size() const { return count; }
    void display() const {
        cout << "\n  --- Active orders ---\n";
        if (!head) { cout << "  No active orders.\n"; return; }
        for (Node* p = head; p; p = p->next) printOrder(p->o);
    }
};
