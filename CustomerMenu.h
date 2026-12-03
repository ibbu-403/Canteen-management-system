// ============================================================
// CustomerMenu.h  --  ZAINAB
// Everything a customer can do: browse / search / sort the menu,
// manage the cart (with undo), place orders, track orders, see history.
// ============================================================
#pragma once
#include "Types.h"
#include "Menu.h"
#include "Cart.h"
#include "Orders.h"
#include "Graph.h"
#include "History.h"

inline void customerMenu(User& u, MenuTree& menu, OrderQueue& q, ActiveOrders& active,
                         CampusGraph& campus, History& hist) {
    Cart cart;
    while (true) {
        cout << "\n===== CUSTOMER MENU (" << u.name << ") =====\n"
             << " 1. View menu\n"
             << " 2. View menu sorted (price / name)\n"
             << " 3. Search for an item\n"
             << " 4. Add item to cart\n"
             << " 5. Remove item from cart\n"
             << " 6. Undo last cart action\n"
             << " 7. View cart\n"
             << " 8. Place order\n"
             << " 9. Check order status\n"
             << "10. My past orders\n"
             << " 0. Logout\n";
        int c = readInt("Choose: ", 0, 10);

        if (c == 0) {
            if (!cart.isEmpty() && !askYesNo("Your cart is not empty and will be lost. Logout anyway?")) continue;
            return;
        }
        else if (c == 1) menu.display();
        else if (c == 2) {
            int by = readInt("Sort by  1) Price  2) Name: ", 1, 2);
            int alg = readInt("Algorithm  1) Merge Sort  2) Bubble Sort: ", 1, 2);
            menu.displaySorted(by == 1 ? 'p' : 'n', alg == 1);
        }
        else if (c == 3) {
            int how = readInt("Search by  1) Name  2) Item ID: ", 1, 2);
            if (how == 2) {
                MenuItem* m = menu.searchById(readInt("Item ID: ", 1, 999999));
                if (m) { MenuTree::printHeader(); MenuTree::printItem(*m); }
                else cout << "  No item with that ID.\n";
            } else {
                string name = readNonEmpty("Item name (or the first letters): ");
                MenuItem* m = menu.searchByName(name);
                if (m) { MenuTree::printHeader(); MenuTree::printItem(*m); }
                else {
                    vector<MenuItem> v = menu.searchPrefix(name);
                    if (v.empty()) cout << "  No matching items.\n";
                    else { cout << "  Items starting with \"" << name << "\":"; MenuTree::printHeader(); for (auto& x : v) MenuTree::printItem(x); }
                }
            }
        }
        else if (c == 4) {
            MenuItem* m = menu.searchById(readInt("Item ID (see the menu): ", 1, 999999));
            if (!m) { cout << "  No item with that ID.\n"; continue; }
            int qty = readInt("Quantity (1-20): ", 1, 20);
            cart.addItem(*m, qty);
            cout << "  Added " << qty << " x " << m->name << ".\n";
        }
        else if (c == 5) {
            if (cart.isEmpty()) { cout << "  Your cart is empty.\n"; continue; }
            cart.display();
            if (cart.removeItem(readInt("Item ID to remove: ", 1, 999999))) cout << "  Removed.\n";
            else cout << "  That item is not in your cart.\n";
        }
        else if (c == 6) {
            if (cart.undo()) { cout << "  Last action undone.\n"; cart.display(); }
            else cout << "  Nothing to undo.\n";
        }
        else if (c == 7) cart.display();
        else if (c == 8) {
            if (cart.isEmpty()) { cout << "  Your cart is empty.\n"; continue; }
            cart.display();
            vector<string> locs = campus.locations();
            cout << "\n  Delivery locations:\n";
            for (size_t i = 0; i < locs.size(); i++) cout << "   " << i + 1 << ". " << locs[i] << "\n";
            string place = locs[(size_t)readInt("Deliver to (number): ", 1, (int)locs.size()) - 1];
            Route r = campus.shortestRoute(CANTEEN, place);
            if (!r.found) { cout << "  Sorry, there is no delivery route to " << place << " right now.\n"; continue; }
            double charge = campus.deliveryCharge(r.distance);
            printRoute(r);
            cout << "  Items:    " << money(cart.total()) << "\n"
                 << "  Delivery: " << money(charge) << "\n"
                 << "  TOTAL:    " << money(cart.total() + charge) << "\n";
            if (!askYesNo("Confirm order")) { cout << "  Order cancelled.\n"; continue; }
            int id = q.placeOrder(u.id, cart, place, charge);
            cout << "  Order placed! Your order ID is #" << id << ". Orders waiting before yours: " << q.size() - 1 << "\n";
        }
        else if (c == 9) {
            int id = readInt("Order ID: ", 1, 999999);
            Order o;
            if (Order* p = active.find(id)) o = *p;
            else if (Order* p = q.find(id)) o = *p;
            else if (!hist.findOrder(id, o)) { cout << "  No order found with that ID.\n"; continue; }
            if (o.customerId != u.id) { cout << "  No order found with that ID.\n"; continue; }
            printOrder(o);
        }
        else if (c == 10) hist.showForCustomer(u.id);
    }
}
