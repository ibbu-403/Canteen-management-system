// ============================================================
// StaffMenu.h  --  ZAINAB
// Canteen staff: process the pending queue, track active orders,
// update order status and hand finished orders to the history.
// ============================================================
#pragma once
#include "Types.h"
#include "Orders.h"
#include "Graph.h"
#include "History.h"

inline void staffMenu(User& u, OrderQueue& q, ActiveOrders& active, CampusGraph& campus, History& hist) {
    while (true) {
        cout << "\n===== STAFF MENU (" << u.name << ") =====\n"
             << "1. View pending orders\n"
             << "2. Process next order\n"
             << "3. View active orders\n"
             << "4. Update order status\n"
             << "5. View delivery route of an active order\n"
             << "0. Logout\n";
        int c = readInt("Choose: ", 0, 5);

        if (c == 0) return;
        else if (c == 1) q.display();
        else if (c == 2) {
            Order o;
            if (!q.processNext(o)) { cout << "  No pending orders.\n"; continue; }
            o.status = "Preparing";
            active.add(o);
            cout << "  Now processing:\n";
            printOrder(o);
            Route r = campus.shortestRoute(CANTEEN, o.location);
            printRoute(r);
        }
        else if (c == 3) active.display();
        else if (c == 4) {
            if (active.size() == 0) { cout << "  No active orders.\n"; continue; }
            active.display();
            int id = readInt("Order ID: ", 1, 999999);
            Order* o = active.find(id);
            if (!o) { cout << "  That order is not active.\n"; continue; }
            int s = readInt("New status  1) Preparing  2) Out for Delivery  3) Delivered: ", 1, 3);
            if (s == 1) { active.updateStatus(id, "Preparing"); cout << "  Status updated.\n"; }
            else if (s == 2) { active.updateStatus(id, "Out for Delivery"); cout << "  Status updated.\n"; }
            else {
                Order done = *o;                       // copy before removing it from the list
                done.status = "Delivered";
                active.remove(id);
                hist.addOrder(done);
                cout << "  Order #" << id << " delivered and saved to the order history.\n";
            }
        }
        else if (c == 5) {
            int id = readInt("Order ID: ", 1, 999999);
            Order* o = active.find(id);
            if (!o) { cout << "  That order is not active.\n"; continue; }
            Route r = campus.shortestRoute(CANTEEN, o->location);
            printRoute(r);
            if (r.found) cout << "  Delivery charge: " << money(campus.deliveryCharge(r.distance)) << "\n";
        }
    }
}
