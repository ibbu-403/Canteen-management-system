// ============================================================
// Types.h  --  SHARED (both members)
// Common structs and input/output helpers used by every file.
// ============================================================
#pragma once
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <cctype>
using namespace std;

const string CANTEEN = "Canteen";   // starting point of every delivery

struct MenuItem { int id = 0; string name; string category; double price = 0; };
struct CartItem { MenuItem item; int qty = 0; };
struct Order {
    int id = 0;
    string customerId;
    vector<CartItem> items;
    double total = 0;          // items total + delivery charge
    string location;
    string status;             // Pending, Preparing, Out for Delivery, Delivered
};
struct User  { string id, name, password, role; };   // role: customer / staff / admin
struct Route { bool found = false; double distance = 0; vector<string> path; };

// ---------- string helpers ----------
inline string clean(string s) {                 // trims spaces, '|' is our file separator
    for (char& c : s) if (c == '|') c = '/';
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}
inline string toLower(string s) {
    for (char& c : s) c = (char)tolower((unsigned char)c);
    return s;
}
inline vector<string> split(const string& s, char d) {
    vector<string> out; string cur;
    for (char c : s) { if (c == d) { out.push_back(cur); cur.clear(); } else cur += c; }
    out.push_back(cur);
    return out;
}
inline string money(double v) {
    ostringstream o; o << "Rs " << fixed << setprecision(2) << v;
    return o.str();
}

// ---------- safe input helpers (never crash on bad input) ----------
inline string readLine(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) { cout << "\nInput ended. Exiting.\n"; exit(0); }
    return clean(s);
}
inline int readInt(const string& prompt, int lo, int hi) {
    while (true) {
        string s = readLine(prompt);
        try {
            size_t pos = 0; int v = stoi(s, &pos);
            if (pos == s.size() && v >= lo && v <= hi) return v;
        } catch (...) {}
        cout << "  Invalid input. Enter a number from " << lo << " to " << hi << ".\n";
    }
}
inline double readDouble(const string& prompt, double lo) {
    while (true) {
        string s = readLine(prompt);
        try {
            size_t pos = 0; double v = stod(s, &pos);
            if (pos == s.size() && v >= lo) return v;
        } catch (...) {}
        cout << "  Invalid input. Enter a number >= " << lo << ".\n";
    }
}
inline bool askYesNo(const string& prompt) {
    while (true) {
        string s = toLower(readLine(prompt + " (y/n): "));
        if (s == "y" || s == "yes") return true;
        if (s == "n" || s == "no") return false;
    }
}
inline string readNonEmpty(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        if (!s.empty()) return s;
        cout << "  This field cannot be empty.\n";
    }
}

inline void printOrder(const Order& o) {
    cout << "  Order #" << o.id << " | Customer: " << o.customerId
         << " | To: " << o.location << " | Status: " << o.status << "\n";
    for (const CartItem& c : o.items)
        cout << "      " << c.qty << " x " << c.item.name << " (" << money(c.item.price) << ")\n";
    cout << "      Total: " << money(o.total) << "\n";
}
