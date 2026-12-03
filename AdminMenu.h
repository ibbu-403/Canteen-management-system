// ============================================================
// AdminMenu.h  --  IBRAHEEM
// Admin: manage menu items, users, campus locations and paths,
// view order logs / sales, run the performance analysis.
// Changes are saved to the data files straight away.
// ============================================================
#pragma once
#include "Types.h"
#include "User.h"
#include "Menu.h"
#include "Graph.h"
#include "History.h"
#include "Performance.h"

// shows the locations as a numbered list and returns the chosen one ("" if there are none)
inline string pickLocation(CampusGraph& campus, const string& prompt) {
    vector<string> locs = campus.locations();
    if (locs.empty()) return "";
    for (size_t i = 0; i < locs.size(); i++) cout << "   " << i + 1 << ". " << locs[i] << "\n";
    return locs[(size_t)readInt(prompt, 1, (int)locs.size()) - 1];
}

inline void adminMenu(User& u, UserManager& um, MenuTree& menu, CampusGraph& campus, History& hist) {
    while (true) {
        cout << "\n===== ADMIN MENU (" << u.name << ") =====\n"
             << " 1. Add menu item          9. Remove location\n"
             << " 2. Edit menu item        10. Add / update path\n"
             << " 3. Delete menu item      11. Remove path\n"
             << " 4. View menu             12. View campus map\n"
             << " 5. View all users        13. View order logs\n"
             << " 6. Add staff account     14. View total sales\n"
             << " 7. Delete user           15. Run performance analysis\n"
             << " 8. Add location           0. Logout\n";
        int c = readInt("Choose: ", 0, 15);

        if (c == 0) return;
        else if (c == 1) {
            MenuItem m;
            m.id = menu.nextId();
            m.name = readNonEmpty("Item name: ");
            m.category = readNonEmpty("Category: ");
            m.price = readDouble("Price (Rs): ", 1);
            if (menu.addItem(m)) { menu.save(); cout << "  Added with ID " << m.id << ".\n"; }
            else cout << "  Could not add: an item with that name already exists.\n";
        }
        else if (c == 2) {
            menu.display();
            MenuItem* cur = menu.searchById(readInt("ID of the item to edit: ", 1, 999999));
            if (!cur) { cout << "  No item with that ID.\n"; continue; }
            MenuItem m = *cur;                                   // copy: the original may move in the tree
            string s = readLine("New name (Enter to keep \"" + m.name + "\"): ");
            if (!s.empty()) m.name = s;
            s = readLine("New category (Enter to keep \"" + m.category + "\"): ");
            if (!s.empty()) m.category = s;
            m.price = readDouble("New price (Rs): ", 1);
            if (menu.editItem(m.id, m)) { menu.save(); cout << "  Item updated.\n"; }
            else cout << "  Could not update: that name is already used by another item.\n";
        }
        else if (c == 3) {
            menu.display();
            int id = readInt("ID of the item to delete: ", 1, 999999);
            if (menu.searchById(id) && askYesNo("Delete this item?") && menu.deleteItem(id)) { menu.save(); cout << "  Item deleted.\n"; }
            else cout << "  Nothing deleted.\n";
        }
        else if (c == 4) menu.display();
        else if (c == 5) um.displayAll();
        else if (c == 6) {
            User s;
            s.id = readNonEmpty("Staff ID: ");
            s.name = readNonEmpty("Staff name: ");
            s.password = readNonEmpty("Password: ");
            s.role = "staff";
            if (um.registerUser(s)) { um.save(); cout << "  Staff account created.\n"; }
            else cout << "  That ID is already taken.\n";
        }
        else if (c == 7) {
            um.displayAll();
            string id = readNonEmpty("ID of the user to delete: ");
            if (id == u.id) cout << "  You cannot delete your own account.\n";
            else if (um.removeUser(id)) { um.save(); cout << "  User deleted.\n"; }
            else cout << "  No user with that ID.\n";
        }
        else if (c == 8) {
            string name = readNonEmpty("New location name: ");
            if (campus.addLocation(name)) { campus.save(); cout << "  Location added. Now connect it with a path (option 10).\n"; }
            else cout << "  That location already exists.\n";
        }
        else if (c == 9) {
            string name = pickLocation(campus, "Location to remove (number): ");
            if (name.empty()) { cout << "  No locations.\n"; continue; }
            if (campus.removeLocation(name)) { campus.save(); cout << "  Removed " << name << ".\n"; }
            else cout << "  The canteen cannot be removed.\n";
        }
        else if (c == 10) {
            if (campus.locations().size() < 2) { cout << "  Add at least two locations first.\n"; continue; }
            string a = pickLocation(campus, "First location (number): ");
            string b = pickLocation(campus, "Second location (number): ");
            double d = readDouble("Distance in metres: ", 1);
            if (campus.addPath(a, b, d)) { campus.save(); cout << "  Path saved: " << a << " <-> " << b << " (" << d << " m).\n"; }
            else cout << "  Invalid path (the two locations must be different).\n";
        }
        else if (c == 11) {
            string a = pickLocation(campus, "First location (number): ");
            if (a.empty()) { cout << "  No locations.\n"; continue; }
            string b = pickLocation(campus, "Second location (number): ");
            if (campus.removePath(a, b)) { campus.save(); cout << "  Path removed.\n"; }
            else cout << "  There is no path between those two.\n";
        }
        else if (c == 12) campus.displayMap();
        else if (c == 13) hist.showAll();
        else if (c == 14) cout << "\n  Total sales: " << money(hist.totalSales()) << "\n";
        else if (c == 15) runPerformanceAnalysis();
    }
}
