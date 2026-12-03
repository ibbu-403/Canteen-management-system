// ============================================================
// GIKI Canteen Order & Delivery Management System
// CS-214 Data Structures & Algorithms -- Semester Project
// main.cpp -- IBRAHEEM (login flow). Everything else lives in the headers.
// Build:  g++ -std=c++17 main.cpp -o canteen      Run from the project folder.
// ============================================================
#include "Types.h"
#include "User.h"
#include "Menu.h"
#include "History.h"
#include "AdminMenu.h"
#include "Cart.h"
#include "Orders.h"
#include "Graph.h"
#include "CustomerMenu.h"
#include "StaffMenu.h"

int main() {
    UserManager users;
    MenuTree menu;
    CampusGraph campus;
    History history;
    OrderQueue pending;
    ActiveOrders active;

    users.load();
    menu.load();
    campus.load();
    history.load();
    OrderQueue::setNextId(history.maxOrderId() + 1);

    cout << "==========================================\n"
         << "   GIKI CANTEEN ORDER & DELIVERY SYSTEM\n"
         << "==========================================\n";

    while (true) {
        cout << "\n1. Login\n2. Register (customer)\n0. Exit\n";
        int c = readInt("Choose: ", 0, 2);

        if (c == 0) break;
        else if (c == 1) {
            string id = readNonEmpty("ID: ");
            string pw = readNonEmpty("Password: ");
            User u;
            if (!users.login(id, pw, u)) { cout << "  Wrong ID or password.\n"; continue; }
            cout << "\n  Welcome, " << u.name << " (" << u.role << ")!\n";
            if (u.role == "admin")      adminMenu(u, users, menu, campus, history);
            else if (u.role == "staff") staffMenu(u, pending, active, campus, history);
            else                        customerMenu(u, menu, pending, active, campus, history);
        }
        else if (c == 2) {
            User u;
            u.id = readNonEmpty("Choose an ID: ");
            u.name = readNonEmpty("Your name: ");
            u.password = readNonEmpty("Choose a password: ");
            u.role = "customer";
            if (users.registerUser(u)) { users.save(); cout << "  Registered! You can log in now.\n"; }
            else cout << "  That ID is already taken.\n";
        }
    }

    users.save(); menu.save(); campus.save(); history.save();
    cout << "\nAll data saved. Goodbye!\n";
    return 0;
}
