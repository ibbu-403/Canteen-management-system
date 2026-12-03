// ============================================================
// Performance.h  --  ZAINAB
// F9: Performance analysis. Times sorting, searching and routing on
//     generated data and prints the result next to the theory.
// ============================================================
#pragma once
#include <random>
#include <algorithm>
#include "Types.h"
#include "Timer.h"
#include "Menu.h"
#include "Graph.h"

inline void runPerformanceAnalysis() {
    const int N = 2000;
    cout << "\n  --- Performance analysis (generated data, " << N << " menu items) ---\n";

    // generate items with shuffled names so the BST stays balanced
    vector<MenuItem> items;
    mt19937 rng(42);
    for (int i = 1; i <= N; i++) {
        ostringstream nm; nm << "item_" << setw(4) << setfill('0') << i;
        items.push_back(MenuItem{i, nm.str(), "Test", (double)(rng() % 1000 + 1)});
    }
    shuffle(items.begin(), items.end(), rng);

    Timer t;
    vector<MenuItem> a = items, b = items;
    t.start(); MenuTree::mergeSort(a, 'p');  double mergeMs  = t.stopMs();
    t.start(); MenuTree::bubbleSort(b, 'p'); double bubbleMs = t.stopMs();

    MenuTree tree;
    for (const MenuItem& m : items) tree.addItem(m);
    const int LOOKUPS = 1000;
    t.start();
    for (int i = 0; i < LOOKUPS; i++) tree.searchByName(items[i].name);
    double bstMs = t.stopMs();
    t.start();
    for (int i = 0; i < LOOKUPS; i++) tree.searchById(items[i].id);
    double hashMs = t.stopMs();
    t.start();
    int found = 0;
    for (int i = 0; i < LOOKUPS; i++)
        for (const MenuItem& m : items) if (m.name == items[i].name) { found++; break; }
    double linearMs = t.stopMs();

    CampusGraph g;                                  // synthetic campus: 100 locations
    for (int i = 0; i < 100; i++) g.addLocation("N" + to_string(i));
    for (int i = 0; i < 99; i++) g.addPath("N" + to_string(i), "N" + to_string(i + 1), 50 + i % 7);
    for (int i = 0; i + 7 < 100; i++) g.addPath("N" + to_string(i), "N" + to_string(i + 7), 400);
    const int RUNS = 100;
    t.start();
    for (int i = 0; i < RUNS; i++) g.shortestRoute("N0", "N99");
    double dijkstraMs = t.stopMs() / RUNS;

    ios::fmtflags oldFlags = cout.flags(); streamsize oldPrec = cout.precision();
    cout << fixed << setprecision(4);
    cout << "\n  " << left << setw(36) << "Operation" << setw(16) << "Time (ms)" << "Theory\n";
    cout << "  " << string(66, '-') << "\n";
    cout << "  " << left << setw(36) << "Merge Sort (all items)"       << setw(16) << mergeMs  << "O(n log n)\n";
    cout << "  " << left << setw(36) << "Bubble Sort (all items)"      << setw(16) << bubbleMs << "O(n^2)\n";
    cout << "  " << left << setw(36) << "BST search by name (x1000)"   << setw(16) << bstMs    << "O(log n) each\n";
    cout << "  " << left << setw(36) << "Hash search by ID (x1000)"    << setw(16) << hashMs   << "O(1) each\n";
    cout << "  " << left << setw(36) << "Linear search by name (x1000)"<< setw(16) << linearMs<< "O(n) each\n";
    cout << "  " << left << setw(36) << "Dijkstra, 100 locations (avg)"<< setw(16) << dijkstraMs << "O(V^2)\n";
    cout << "\n  Merge Sort was " << (mergeMs > 0 ? bubbleMs / mergeMs : 0) << "x faster than Bubble Sort on this data.\n";
    if (found != LOOKUPS) cout << "  (warning: linear search missed some items)\n";
    cout.flags(oldFlags); cout.precision(oldPrec);                 // restore normal number formatting
}
