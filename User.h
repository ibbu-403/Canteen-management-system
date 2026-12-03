// ============================================================
// User.h  --  IBRAHEEM
// F1: Registration / Login using a hand-made HASH MAP
//     (array of buckets + linked list chaining) and FILE HANDLING.
// ============================================================
#pragma once
#include <fstream>
#include <algorithm>
#include "Types.h"

class UserManager {
    struct Node { User u; Node* next; };
    static const int SIZE = 31;
    Node* table[SIZE];
    int count = 0;

    int hashOf(const string& id) const {            // djb2 hash
        unsigned long h = 5381;
        for (char c : id) h = h * 33 + (unsigned char)c;
        return (int)(h % SIZE);
    }
    Node* findNode(const string& id) const {
        for (Node* p = table[hashOf(id)]; p; p = p->next)
            if (p->u.id == id) return p;
        return nullptr;
    }
    void clearAll() {
        for (int i = 0; i < SIZE; i++) {
            Node* p = table[i];
            while (p) { Node* n = p->next; delete p; p = n; }
            table[i] = nullptr;
        }
        count = 0;
    }
    bool hasRole(const string& role) const {
        for (int i = 0; i < SIZE; i++)
            for (Node* p = table[i]; p; p = p->next)
                if (p->u.role == role) return true;
        return false;
    }

public:
    UserManager() { for (int i = 0; i < SIZE; i++) table[i] = nullptr; }
    ~UserManager() { clearAll(); }
    UserManager(const UserManager&) = delete;
    UserManager& operator=(const UserManager&) = delete;

    bool registerUser(User u) {                     // false if ID already exists
        if (u.id.empty() || findNode(u.id)) return false;
        int h = hashOf(u.id);
        table[h] = new Node{u, table[h]};
        count++;
        return true;
    }
    bool login(string id, string pw, User& out) {
        Node* n = findNode(id);
        if (!n || n->u.password != pw) return false;
        out = n->u;
        return true;
    }
    bool removeUser(string id) {
        int h = hashOf(id);
        Node* prev = nullptr;
        for (Node* p = table[h]; p; prev = p, p = p->next) {
            if (p->u.id == id) {
                if (prev) prev->next = p->next; else table[h] = p->next;
                delete p; count--;
                return true;
            }
        }
        return false;
    }
    int size() const { return count; }

    void displayAll() {
        vector<User> all;
        for (int i = 0; i < SIZE; i++)
            for (Node* p = table[i]; p; p = p->next) all.push_back(p->u);
        sort(all.begin(), all.end(), [](const User& a, const User& b) { return a.id < b.id; });
        cout << "\n  " << left << setw(14) << "ID" << setw(22) << "Name" << "Role\n";
        cout << "  " << string(46, '-') << "\n";
        for (const User& u : all)
            cout << "  " << left << setw(14) << u.id << setw(22) << u.name << u.role << "\n";
        cout << "  Total users: " << all.size() << "\n";
    }

    void save() {
        ofstream f("data/users.txt");
        if (!f) { cout << "  (Could not save users. Run the program from the project folder.)\n"; return; }
        for (int i = 0; i < SIZE; i++)
            for (Node* p = table[i]; p; p = p->next)
                f << p->u.id << "|" << p->u.name << "|" << p->u.password << "|" << p->u.role << "\n";
    }
    void load() {
        clearAll();
        ifstream f("data/users.txt");
        string line;
        while (f && getline(f, line)) {
            vector<string> p = split(line, '|');
            if (p.size() == 4) registerUser(User{p[0], p[1], p[2], p[3]});
        }
        if (!hasRole("admin"))                      // make sure someone can always log in as admin
            registerUser(User{"admin", "Administrator", "admin123", "admin"});
    }
};
