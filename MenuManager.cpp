#include "MenuManager.h"

MenuManager::MenuManager() : nextId_(1) {}

int MenuManager::addItem(const std::string& name, const std::string& category, double price) {
    MenuItem item(nextId_++, name, category, price);
    list_.append(item);
    hash_.insert(item);
    trie_.insert(item.name, item.id);
    return item.id;
}

bool MenuManager::addItemWithId(const MenuItem& item) {
    if (findById(item.id)) return false;
    list_.append(item);
    hash_.insert(item);
    trie_.insert(item.name, item.id);
    if (item.id >= nextId_) nextId_ = item.id + 1;
    return true;
}

MenuItem* MenuManager::findById(int id) { return hash_.find(id); }
const MenuItem* MenuManager::findById(int id) const { return hash_.find(id); }

int MenuManager::findIdByName(const std::string& name) const {
    return trie_.searchId(name);
}

bool MenuManager::updateItem(int id, const std::string& name,
                             const std::string& category, double price) {
    MenuItem* existing = findById(id);
    if (!existing) return false;

    std::string oldName = existing->name;

    list_.update(id, name, category, price);

    MenuItem* h = hash_.find(id);
    if (h) { h->name = name; h->category = category; h->price = price; }

    if (oldName != name) {
        trie_.remove(oldName);
        trie_.insert(name, id);
    }
    return true;
}

bool MenuManager::deleteItem(int id) {
    MenuItem* m = hash_.find(id);
    if (!m) return false;
    std::string name = m->name;
    hash_.remove(id);
    list_.remove(id);
    trie_.remove(name);
    return true;
}

std::vector<MenuItem> MenuManager::listAll() const {
    return list_.toVector();
}

std::vector<MenuItem> MenuManager::listByCategory(const std::string& category) const {
    std::vector<MenuItem> out;
    for (const auto& m : list_.toVector()) {
        if (m.category == category) out.push_back(m);
    }
    return out;
}

std::vector<std::pair<std::string,int>>
MenuManager::autocomplete(const std::string& prefix) const {
    return trie_.autocomplete(prefix);
}

void MenuManager::seedDefaults() {
    struct Seed { const char* name; const char* cat; double price; };
    Seed items[] = {
        {"Fried Rice",            "Food",     8.50},
        {"Fried Chicken",         "Food",     9.90},
        {"French Fries",          "Food",     5.50},
        {"Grilled Chicken",       "Food",    12.00},
        {"Beef Burger",           "Food",    14.00},
        {"Cheese Burger",         "Food",    13.50},
        {"Chicken Burger",        "Food",    12.50},
        {"Spaghetti Bolognese",   "Food",    15.00},
        {"Pizza Margherita",      "Food",    18.00},
        {"Pizza Pepperoni",       "Food",    20.00},
        {"Chicken Wings",         "Food",    11.00},
        {"Caesar Salad",          "Food",    10.00},
        {"Garlic Bread",          "Food",     6.50},
        {"Mushroom Soup",         "Food",     7.00},
        {"Nasi Lemak",            "Food",     8.00},
        {"Mee Goreng",            "Food",     7.50},
        {"Coca Cola",             "Drinks",   3.50},
        {"Orange Juice",          "Drinks",   5.00},
        {"Apple Juice",           "Drinks",   5.00},
        {"Iced Tea",              "Drinks",   3.00},
        {"Hot Coffee",            "Drinks",   4.50},
        {"Iced Coffee",           "Drinks",   5.50},
        {"Mineral Water",         "Drinks",   2.00},
        {"Lemonade",              "Drinks",   4.00},
        {"Strawberry Milkshake",  "Drinks",   7.00},
        {"Chocolate Cake",        "Desserts", 8.00},
        {"Cheesecake",            "Desserts", 9.00},
        {"Vanilla Ice Cream",     "Desserts", 5.00},
        {"Tiramisu",              "Desserts",10.00},
        {"Brownie",               "Desserts", 6.00},
        {"Apple Pie",             "Desserts", 7.50},
        {"Mango Pudding",         "Desserts", 6.50},
    };
    for (const auto& s : items) addItem(s.name, s.cat, s.price);
}
