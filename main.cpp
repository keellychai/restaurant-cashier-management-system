// Restaurant Cashier Management System
// Demonstrates Trie, Linked List, Queue, Stack, BST and Hash Table.
//
// Build: g++ *.cpp -o RestaurantCashierSystem
// Run:   ./RestaurantCashierSystem

#include "MenuManager.h"
#include "OrderManager.h"
#include "TransactionManager.h"
#include "BST.h"
#include "Trie.h"
#include "HashTable.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <limits>
#include <chrono>
#include <random>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace {

// ---------- Input helpers ----------

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    if (!std::getline(std::cin, s)) {
        std::cout << "\n[EOF on stdin] Exiting.\n";
        std::exit(0);
    }
    return s;
}

int readInt(const std::string& prompt, int fallback = -1) {
    std::string s = readLine(prompt);
    try {
        return std::stoi(s);
    } catch (...) {
        return fallback;
    }
}

double readDouble(const std::string& prompt, double fallback = 0.0) {
    std::string s = readLine(prompt);
    try {
        return std::stod(s);
    } catch (...) {
        return fallback;
    }
}

void pause() {
    std::cout << "\nPress ENTER to continue...";
    std::string s;
    std::getline(std::cin, s);
}

// ---------- Display helpers ----------

void printHeader(const std::string& title) {
    std::cout << "\n===== " << title << " =====\n";
}

void printMenuTable(const std::vector<MenuItem>& items) {
    if (items.empty()) {
        std::cout << "  (no menu items)\n";
        return;
    }
    std::cout << std::left
              << std::setw(5)  << "ID"
              << std::setw(28) << "Name"
              << std::setw(12) << "Category"
              << std::right << std::setw(10) << "Price"
              << "\n";
    std::cout << std::string(55, '-') << "\n";
    for (const auto& m : items) {
        std::cout << std::left
                  << std::setw(5)  << m.id
                  << std::setw(28) << m.name
                  << std::setw(12) << m.category
                  << std::right << std::setw(10)
                  << std::fixed << std::setprecision(2) << m.price
                  << "\n";
    }
}

void printReceipt(const Transaction& t) {
    std::cout << "\n";
    std::cout << "      RESTAURANT CASHIER RECEIPT      \n";
    std::cout << std::string(40, '=') << "\n";
    std::cout << "Transaction ID : " << t.id << "\n";
    std::cout << "Timestamp      : " << t.timestamp << "\n";
    std::cout << "Customer       : " << t.customerName;
    if (t.customerTicket > 0) std::cout << " (#" << t.customerTicket << ")";
    std::cout << "\n";
    std::cout << "Payment Method : " << t.paymentMethod << "\n";
    std::cout << std::string(40, '-') << "\n";
    std::cout << std::left << std::setw(20) << "Item"
              << std::right << std::setw(5) << "Qty"
              << std::setw(7) << "Unit"
              << std::setw(8) << "Total" << "\n";
    std::cout << std::string(40, '-') << "\n";
    for (const auto& l : t.items) {
        std::cout << std::left  << std::setw(20) << l.name
                  << std::right << std::setw(5)  << l.quantity
                  << std::setw(7) << std::fixed << std::setprecision(2) << l.unitPrice
                  << std::setw(8) << std::fixed << std::setprecision(2)
                  << l.unitPrice * l.quantity << "\n";
    }
    std::cout << std::string(40, '-') << "\n";
    std::cout << std::left  << std::setw(25) << "Subtotal"
              << std::right << std::setw(15) << std::fixed << std::setprecision(2)
              << t.subtotal << "\n";
    std::cout << std::left  << std::setw(25) << "Tax (10%)"
              << std::right << std::setw(15) << std::fixed << std::setprecision(2)
              << t.tax << "\n";
    std::cout << std::left  << std::setw(25) << "GRAND TOTAL"
              << std::right << std::setw(15) << std::fixed << std::setprecision(2)
              << t.total << "\n";
    std::cout << std::string(40, '=') << "\n";
    std::cout << "        Thank you, come again!        \n\n";
}

// ---------- Submenus ----------

void handleManageMenu(MenuManager& mm) {
    while (true) {
        printHeader("MANAGE MENU");
        std::cout << "1. Add menu item\n"
                     "2. View all menu items\n"
                     "3. View item by ID\n"
                     "4. Update menu item\n"
                     "5. Delete menu item\n"
                     "6. View by category\n"
                     "7. Back\n";
        int c = readInt("Choice: ");
        if (c == 1) {
            std::string name = readLine("Name: ");
            std::string cat  = readLine("Category (Food/Drinks/Desserts): ");
            double price     = readDouble("Price: ");
            if (name.empty() || price <= 0) {
                std::cout << "Invalid input.\n";
            } else {
                int id = mm.addItem(name, cat, price);
                std::cout << "Added with ID " << id << ".\n";
            }
        } else if (c == 2) {
            printMenuTable(mm.listAll());
        } else if (c == 3) {
            int id = readInt("Item ID: ");
            const MenuItem* m = mm.findById(id);
            if (m) printMenuTable({*m});
            else std::cout << "Not found.\n";
        } else if (c == 4) {
            int id = readInt("Item ID: ");
            MenuItem* m = mm.findById(id);
            if (!m) { std::cout << "Not found.\n"; continue; }
            std::cout << "Current: " << m->name << " | " << m->category
                      << " | " << m->price << "\n";
            std::string name = readLine("New name: ");
            std::string cat  = readLine("New category: ");
            double price     = readDouble("New price: ");
            if (mm.updateItem(id, name, cat, price))
                std::cout << "Updated.\n";
            else std::cout << "Update failed.\n";
        } else if (c == 5) {
            int id = readInt("Item ID to delete: ");
            std::cout << (mm.deleteItem(id) ? "Deleted.\n" : "Not found.\n");
        } else if (c == 6) {
            std::string cat = readLine("Category: ");
            printMenuTable(mm.listByCategory(cat));
        } else if (c == 7) {
            return;
        } else {
            std::cout << "Invalid choice.\n";
        }
        pause();
    }
}

void handleSearchTrie(const MenuManager& mm) {
    printHeader("SEARCH MENU (TRIE)");
    std::string prefix = readLine("Enter prefix (e.g. 'fri'): ");
    if (prefix.empty()) { std::cout << "Empty prefix.\n"; return; }
    auto matches = mm.autocomplete(prefix);
    if (matches.empty()) {
        std::cout << "No menu items match prefix '" << prefix << "'.\n";
        return;
    }
    std::cout << "Suggestions for '" << prefix << "':\n";
    std::vector<MenuItem> rows;
    rows.reserve(matches.size());
    for (const auto& pr : matches) {
        const MenuItem* m = mm.findById(pr.second);
        if (m) rows.push_back(*m);
    }
    std::sort(rows.begin(), rows.end(),
              [](const MenuItem& a, const MenuItem& b){ return a.name < b.name; });
    printMenuTable(rows);
}

void handleCustomerQueue(OrderManager& om) {
    while (true) {
        printHeader("CUSTOMER QUEUE");
        std::cout << "Queue size: " << om.queue().size() << "\n";
        std::cout << "1. Add customer to queue\n"
                     "2. View waiting customers\n"
                     "3. Peek front customer\n"
                     "4. Remove served customer (dequeue)\n"
                     "5. Back\n";
        int c = readInt("Choice: ");
        if (c == 1) {
            std::string name = readLine("Customer name: ");
            if (name.empty()) { std::cout << "Name required.\n"; }
            else {
                Customer cust(om.nextTicket(), name);
                om.queue().enqueue(cust);
                std::cout << "Added " << name << " with ticket #" << cust.ticket << ".\n";
            }
        } else if (c == 2) {
            auto v = om.queue().toVector();
            if (v.empty()) std::cout << "(queue is empty)\n";
            else {
                for (const auto& q : v)
                    std::cout << "  #" << q.ticket << "  " << q.name << "\n";
            }
        } else if (c == 3) {
            Customer cust;
            if (om.queue().front(cust))
                std::cout << "Front: #" << cust.ticket << " " << cust.name << "\n";
            else std::cout << "Queue is empty.\n";
        } else if (c == 4) {
            Customer cust;
            if (om.queue().dequeue(cust))
                std::cout << "Removed: #" << cust.ticket << " " << cust.name << "\n";
            else std::cout << "Queue is empty.\n";
        } else if (c == 5) {
            return;
        }
        pause();
    }
}

void handleCreateOrder(MenuManager& mm, OrderManager& om) {
    printHeader("CREATE ORDER");

    if (!om.hasCustomer()) {
        Customer cust;
        if (om.queue().dequeue(cust)) {
            om.setCurrentCustomer(cust);
            std::cout << "Now serving #" << cust.ticket << " " << cust.name << "\n";
        } else {
            std::string name = readLine("No queue. Enter walk-in name (blank=Walk-in): ");
            if (name.empty()) name = "Walk-in";
            Customer c(om.nextTicket(), name);
            om.setCurrentCustomer(c);
            std::cout << "Now serving #" << c.ticket << " " << c.name << "\n";
        }
    } else {
        std::cout << "Continuing order for #" << om.currentCustomer().ticket
                  << " " << om.currentCustomer().name << "\n";
    }

    while (true) {
        std::cout << "\nCurrent order:\n";
        if (om.lines().empty()) std::cout << "  (empty)\n";
        else {
            for (const auto& l : om.lines()) {
                std::cout << "  " << l.quantity << " x " << l.name
                          << " @ " << std::fixed << std::setprecision(2) << l.unitPrice
                          << " = " << l.unitPrice * l.quantity << "\n";
            }
            std::cout << "  Subtotal: " << std::fixed << std::setprecision(2)
                      << om.subtotal()
                      << "  Tax: "  << om.tax()
                      << "  Total: " << om.total() << "\n";
        }
        std::cout << "\n1. Add item by ID\n"
                     "2. Add item by name (trie lookup)\n"
                     "3. Show menu\n"
                     "4. Done\n";
        int c = readInt("Choice: ");
        if (c == 1) {
            int id  = readInt("Item ID: ");
            int qty = readInt("Quantity: ");
            if (om.addItem(id, qty)) std::cout << "Added.\n";
            else std::cout << "Could not add (invalid id or quantity).\n";
        } else if (c == 2) {
            std::string name = readLine("Item name (exact): ");
            int id = mm.findIdByName(name);
            if (id == -1) { std::cout << "Not found. Try option 2 in main menu for prefix search.\n"; continue; }
            int qty = readInt("Quantity: ");
            if (om.addItem(id, qty)) std::cout << "Added.\n";
            else std::cout << "Could not add.\n";
        } else if (c == 3) {
            printMenuTable(mm.listAll());
        } else if (c == 4) {
            return;
        }
    }
}

void handleUndo(OrderManager& om) {
    printHeader("UNDO LAST ORDER ACTION");
    std::string msg;
    if (om.undoLast(msg)) std::cout << msg << "\n";
    else std::cout << msg << "\n";
}

void handleProcessPayment(OrderManager& om, TransactionManager& tm,
                          const Transaction*& lastReceipt) {
    printHeader("PROCESS PAYMENT");
    if (om.lines().empty()) {
        std::cout << "No items in current order.\n";
        return;
    }
    std::cout << "Subtotal: " << std::fixed << std::setprecision(2) << om.subtotal() << "\n";
    std::cout << "Tax:      " << om.tax() << "\n";
    std::cout << "Total:    " << om.total() << "\n";
    std::string pm = readLine("Payment method (Cash/Card/EWallet): ");
    if (pm.empty()) pm = "Cash";
    Transaction t = tm.createFromOrder(om, pm);
    lastReceipt = tm.find(t.id);
    std::cout << "Payment recorded. Transaction ID: " << t.id << "\n";
    om.clear();
    om.resetCustomer();
}

void handlePrintReceipt(const Transaction* lastReceipt, const TransactionManager& tm) {
    printHeader("PRINT RECEIPT");
    if (lastReceipt) {
        printReceipt(*lastReceipt);
        return;
    }
    int id = readInt("No recent receipt. Enter Transaction ID to print: ");
    const Transaction* t = tm.find(id);
    if (t) printReceipt(*t);
    else std::cout << "Not found.\n";
}

void handleTransactionHistory(TransactionManager& tm) {
    printHeader("TRANSACTION HISTORY (STACK — most recent first)");
    auto ids = tm.historyOrder();
    if (ids.empty()) { std::cout << "(no transactions yet)\n"; return; }
    for (int id : ids) {
        const Transaction* t = tm.find(id);
        if (!t) continue;
        std::cout << "  TXN " << t->id
                  << "  " << t->timestamp
                  << "  " << t->customerName
                  << "  RM " << std::fixed << std::setprecision(2) << t->total
                  << "  (" << t->paymentMethod << ")\n";
    }
}

void handleTransactionReport(const TransactionManager& tm) {
    printHeader("TRANSACTION REPORT (BST IN-ORDER BY ID)");
    auto all = tm.all();
    if (all.empty()) { std::cout << "(no transactions yet)\n"; return; }

    std::cout << std::left
              << std::setw(8)  << "TXN"
              << std::setw(22) << "Timestamp"
              << std::setw(18) << "Customer"
              << std::right << std::setw(10) << "Total"
              << std::setw(10) << "Payment" << "\n";
    std::cout << std::string(70, '-') << "\n";
    double grand = 0.0;
    for (const auto& t : all) {
        std::cout << std::left
                  << std::setw(8)  << t.id
                  << std::setw(22) << t.timestamp
                  << std::setw(18) << t.customerName
                  << std::right << std::setw(10) << std::fixed << std::setprecision(2) << t.total
                  << std::setw(10) << t.paymentMethod << "\n";
        grand += t.total;
    }
    std::cout << std::string(70, '-') << "\n";
    std::cout << "Transactions: " << all.size()
              << "    BST height: " << tm.bst().height()
              << "    Grand total: RM "
              << std::fixed << std::setprecision(2) << grand << "\n";

    int id = readInt("\nSearch a transaction by ID (-1 to skip): ");
    if (id != -1) {
        const Transaction* t = tm.find(id);
        if (t) printReceipt(*t);
        else std::cout << "Not found.\n";
    }
}

// ---------- Performance analysis ----------

std::string syntheticName(int i) {
    static const char* roots[] = {
        "Apple", "Berry", "Cherry", "Date", "Elder", "Fig", "Grape",
        "Honey", "Iris", "Juni", "Kiwi", "Lemon", "Mango", "Nectar",
        "Olive", "Peach", "Quince", "Raspberry", "Straw", "Tomato"
    };
    static const char* suffixes[] = {
        "Cake", "Juice", "Bowl", "Plate", "Soup", "Stew",
        "Salad", "Pie", "Tart", "Roll"
    };
    std::ostringstream os;
    os << roots[i % 20] << suffixes[(i / 20) % 10] << i;
    return os.str();
}

void runPerformanceAnalysis() {
    printHeader("PERFORMANCE ANALYSIS");
    int n = readInt("Dataset size N (default 5000): ", 5000);
    if (n < 100) n = 100;
    int q = readInt("Number of search queries M (default 5000): ", 5000);
    if (q < 100) q = 100;

    std::cout << "\nBuilding structures with N = " << n << " items...\n";

    // Build datasets
    std::vector<MenuItem> items;
    items.reserve(n);
    for (int i = 1; i <= n; ++i) {
        items.emplace_back(i, syntheticName(i), "Synthetic", 1.0 + i * 0.05);
    }

    // Build trie / BST (transaction-id keyed) / hash
    using clock = std::chrono::high_resolution_clock;

    Trie trie;
    auto t0 = clock::now();
    for (const auto& it : items) trie.insert(it.name, it.id);
    auto t1 = clock::now();
    long long trieBuild =
        std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();

    TransactionBST bst;
    {
        // Shuffle insertion order so BST isn't degenerate.
        std::vector<int> order(n);
        for (int i = 0; i < n; ++i) order[i] = i;
        std::mt19937 rng(42);
        std::shuffle(order.begin(), order.end(), rng);
        t0 = clock::now();
        for (int idx : order) {
            Transaction t;
            t.id = items[idx].id;
            t.customerName = items[idx].name;
            t.total = items[idx].price;
            bst.insert(t);
        }
        t1 = clock::now();
    }
    long long bstBuild =
        std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();

    MenuHashTable hash(static_cast<int>(n * 1.4) | 1);
    t0 = clock::now();
    for (const auto& it : items) hash.insert(it);
    t1 = clock::now();
    long long hashBuild =
        std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();

    // Prepare queries
    std::mt19937 rng(123);
    std::uniform_int_distribution<int> distId(1, n);
    std::vector<int> idQueries(q);
    std::vector<std::string> nameQueries(q);
    for (int i = 0; i < q; ++i) {
        int id = distId(rng);
        idQueries[i] = id;
        nameQueries[i] = items[id - 1].name;
    }

    // Trie search (by name)
    int trieHits = 0;
    t0 = clock::now();
    for (const auto& s : nameQueries) {
        if (trie.searchId(s) != -1) ++trieHits;
    }
    t1 = clock::now();
    long long trieSearch =
        std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();

    // BST search (by id)
    int bstHits = 0;
    t0 = clock::now();
    for (int id : idQueries) {
        if (bst.search(id)) ++bstHits;
    }
    t1 = clock::now();
    long long bstSearch =
        std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();

    // Hash search (by id)
    int hashHits = 0;
    t0 = clock::now();
    for (int id : idQueries) {
        if (hash.find(id)) ++hashHits;
    }
    t1 = clock::now();
    long long hashSearch =
        std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();

    std::cout << "\n--- Results ---\n";
    std::cout << "N = " << n << ", M = " << q << " queries\n\n";

    std::cout << std::left << std::setw(14) << "Structure"
              << std::right << std::setw(14) << "Build (us)"
              << std::setw(14) << "Search (us)"
              << std::setw(14) << "Avg (us)"
              << std::setw(10) << "Hits" << "\n";
    std::cout << std::string(66, '-') << "\n";

    auto row = [&](const std::string& name, long long build, long long search, int hits) {
        std::cout << std::left << std::setw(14) << name
                  << std::right << std::setw(14) << build
                  << std::setw(14) << search
                  << std::setw(14) << std::fixed << std::setprecision(3)
                  << (q > 0 ? static_cast<double>(search) / q : 0.0)
                  << std::setw(10) << hits << "\n";
    };
    row("Trie",       trieBuild, trieSearch, trieHits);
    row("BST",        bstBuild,  bstSearch,  bstHits);
    row("HashTable",  hashBuild, hashSearch, hashHits);

    std::cout << "\nBST height: " << bst.height()
              << " (ideal ~" << static_cast<int>(std::log2((double)n) + 1) << ")\n";
    std::cout << "Hash load factor: " << std::fixed << std::setprecision(3)
              << hash.loadFactor()
              << "    Collisions: " << hash.collisions() << "\n";
    std::cout << "Trie nodes: " << trie.nodeCount() << "\n";

    std::cout << "\nComplexity summary\n";
    std::cout << "                  Search     Insert     Delete    Memory\n";
    std::cout << "  Trie            O(L)       O(L)       O(L)      O(N*L*alpha)\n";
    std::cout << "  BST (balanced)  O(log N)   O(log N)   O(log N)  O(N)\n";
    std::cout << "  BST (worst)     O(N)       O(N)       O(N)      O(N)\n";
    std::cout << "  HashTable avg   O(1)       O(1)       O(1)      O(N)\n";
    std::cout << "  HashTable worst O(N)       O(N)       O(N)      O(N)\n";
    std::cout << "  (L = key length, N = number of items)\n";
}

// ---------- Main loop ----------

void printMainMenu() {
    std::cout << "\n===== RESTAURANT CASHIER MANAGEMENT SYSTEM =====\n";
    std::cout << "1.  Manage Menu\n"
                 "2.  Search Menu (Trie)\n"
                 "3.  Customer Queue\n"
                 "4.  Create Order\n"
                 "5.  Undo Last Order Action\n"
                 "6.  Process Payment\n"
                 "7.  Print Receipt\n"
                 "8.  Transaction History\n"
                 "9.  Transaction Report (BST)\n"
                 "10. Performance Analysis\n"
                 "11. Exit\n";
}

} // namespace

int main() {
    MenuManager mm;
    mm.seedDefaults();

    OrderManager om(mm);
    TransactionManager tm;
    const Transaction* lastReceipt = nullptr;

    std::cout << "Welcome to the Restaurant Cashier Management System.\n";
    std::cout << "Seeded with " << mm.totalItems() << " menu items.\n";

    while (true) {
        printMainMenu();
        int choice = readInt("Choice: ");

        switch (choice) {
            case 1:  handleManageMenu(mm); break;
            case 2:  handleSearchTrie(mm); pause(); break;
            case 3:  handleCustomerQueue(om); break;
            case 4:  handleCreateOrder(mm, om); break;
            case 5:  handleUndo(om); pause(); break;
            case 6:  handleProcessPayment(om, tm, lastReceipt); pause(); break;
            case 7:  handlePrintReceipt(lastReceipt, tm); pause(); break;
            case 8:  handleTransactionHistory(tm); pause(); break;
            case 9:  handleTransactionReport(tm); pause(); break;
            case 10: runPerformanceAnalysis(); pause(); break;
            case 11:
                std::cout << "Goodbye.\n";
                return 0;
            default:
                std::cout << "Invalid choice. Please enter 1-11.\n";
        }
    }
}
