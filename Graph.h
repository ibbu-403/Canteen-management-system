// ============================================================
// Graph.h  --  ZAINAB
// F7: Campus map as a GRAPH (adjacency list). Shortest delivery route
//     with DIJKSTRA'S algorithm (array version, O(V^2)); the route is
//     built with RECURSION. FILE HANDLING for data/map.txt.
// ============================================================
#pragma once
#include <map>
#include <fstream>
#include "Types.h"

class CampusGraph {
    struct Edge { string to; double dist; };
    map<string, vector<Edge>> adj;                  // location -> its connections
    static constexpr double INF = 1e18;
    static constexpr double BASE_CHARGE = 30.0;     // Rs
    static constexpr double PER_METRE = 0.10;       // Rs per metre

    // Follows parent links back to the start (recursion), so the path prints start -> end.
    void buildPath(const vector<int>& parent, const vector<string>& nodes, int v, vector<string>& path) const {
        if (v == -1) return;
        buildPath(parent, nodes, parent[v], path);
        path.push_back(nodes[v]);
    }
    void setEdge(const string& a, const string& b, double d) {
        for (Edge& e : adj[a]) if (e.to == b) { e.dist = d; return; }
        adj[a].push_back(Edge{b, d});
    }
    void dropEdge(const string& a, const string& b) {
        vector<Edge>& v = adj[a];
        for (size_t i = 0; i < v.size(); i++)
            if (v[i].to == b) { v.erase(v.begin() + (long)i); return; }
    }

public:
    bool hasLocation(string name) const { return adj.count(name) > 0; }
    bool addLocation(string name) {
        if (name.empty() || hasLocation(name)) return false;
        adj[name];
        return true;
    }
    bool removeLocation(string name) {
        if (name == CANTEEN || !hasLocation(name)) return false;    // the canteen is the delivery start
        adj.erase(name);
        for (auto& kv : adj) dropEdge(kv.first, name);
        return true;
    }
    bool addPath(string a, string b, double dist) {                 // two-way; updates distance if it exists
        if (a == b || dist <= 0 || !hasLocation(a) || !hasLocation(b)) return false;
        setEdge(a, b, dist);
        setEdge(b, a, dist);
        return true;
    }
    bool removePath(string a, string b) {
        if (!hasLocation(a) || !hasLocation(b)) return false;
        bool existed = false;
        for (const Edge& e : adj[a]) if (e.to == b) existed = true;
        if (!existed) return false;
        dropEdge(a, b); dropEdge(b, a);
        return true;
    }
    vector<string> locations() const {
        vector<string> v;
        for (const auto& kv : adj) v.push_back(kv.first);
        return v;
    }
    void displayMap() const {
        cout << "\n  --- Campus map ---\n";
        if (adj.empty()) { cout << "  No locations yet.\n"; return; }
        for (const auto& kv : adj) {
            cout << "  " << kv.first << " -> ";
            if (kv.second.empty()) cout << "(no paths)";
            for (size_t i = 0; i < kv.second.size(); i++)
                cout << (i ? ", " : "") << kv.second[i].to << " (" << kv.second[i].dist << " m)";
            cout << "\n";
        }
    }

    Route shortestRoute(string from, string to) const {             // Dijkstra
        Route r;
        if (!hasLocation(from) || !hasLocation(to)) return r;
        vector<string> nodes = locations();
        int V = (int)nodes.size();
        map<string, int> idx;
        for (int i = 0; i < V; i++) idx[nodes[i]] = i;
        vector<double> dist(V, INF);
        vector<int> parent(V, -1);
        vector<bool> done(V, false);
        int s = idx[from], t = idx[to];
        dist[s] = 0;
        for (int iter = 0; iter < V; iter++) {
            int u = -1;
            for (int i = 0; i < V; i++)                             // closest unvisited node
                if (!done[i] && dist[i] < INF && (u == -1 || dist[i] < dist[u])) u = i;
            if (u == -1) break;
            done[u] = true;
            if (u == t) break;
            for (const Edge& e : adj.at(nodes[u])) {
                int v = idx[e.to];
                if (!done[v] && dist[u] + e.dist < dist[v]) { dist[v] = dist[u] + e.dist; parent[v] = u; }
            }
        }
        if (dist[t] >= INF) return r;                               // not connected
        r.found = true;
        r.distance = dist[t];
        buildPath(parent, nodes, t, r.path);
        return r;
    }
    double deliveryCharge(double distance) const {
        if (distance <= 0) return 0;                                // pickup at the canteen is free
        return BASE_CHARGE + PER_METRE * distance;
    }

    void save() const {
        ofstream f("data/map.txt");
        if (!f) { cout << "  (Could not save map. Run the program from the project folder.)\n"; return; }
        for (const auto& kv : adj) f << "L|" << kv.first << "\n";
        for (const auto& kv : adj)
            for (const Edge& e : kv.second)
                if (kv.first < e.to) f << "E|" << kv.first << "|" << e.to << "|" << e.dist << "\n";
    }
    void load() {
        adj.clear();
        ifstream f("data/map.txt");
        string line;
        vector<vector<string>> edges;
        while (f && getline(f, line)) {
            vector<string> p = split(line, '|');
            if (p.size() == 2 && p[0] == "L") addLocation(p[1]);
            else if (p.size() == 4 && p[0] == "E") edges.push_back(p);
        }
        for (const auto& e : edges) {
            try { addPath(e[1], e[2], stod(e[3])); } catch (...) {}
        }
        addLocation(CANTEEN);                                       // the canteen must always exist
    }
};

inline void printRoute(const Route& r) {
    if (!r.found) { cout << "  No route found.\n"; return; }
    cout << "  Route: ";
    for (size_t i = 0; i < r.path.size(); i++) cout << (i ? " -> " : "") << r.path[i];
    cout << "  (" << r.distance << " m)\n";
}
