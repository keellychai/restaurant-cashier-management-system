#include "OrderManager.h"
#include <sstream>

OrderManager::OrderManager(MenuManager& mm)
    : mm_(mm), hasCustomer_(false), nextTicket_(1) {}

bool OrderManager::addItem(int itemId, int qty) {
    if (qty <= 0) return false;
    MenuItem* item = mm_.findById(itemId);
    if (!item) return false;

    bool merged = false;
    for (auto& l : lines_) {
        if (l.itemId == itemId) {
            l.quantity += qty;
            merged = true;
            break;
        }
    }
    if (!merged) {
        OrderLine l;
        l.itemId = item->id;
        l.name = item->name;
        l.unitPrice = item->price;
        l.quantity = qty;
        lines_.push_back(l);
    }

    OrderAction a;
    a.type = "ADD";
    a.itemId = item->id;
    a.quantity = qty;
    a.unitPrice = item->price;
    a.name = item->name;
    stack_.push(a);
    return true;
}

bool OrderManager::undoLast(std::string& message) {
    OrderAction a;
    if (!stack_.pop(a)) {
        message = "No actions to undo.";
        return false;
    }
    if (a.type == "ADD") {
        for (auto it = lines_.begin(); it != lines_.end(); ++it) {
            if (it->itemId == a.itemId) {
                if (it->quantity > a.quantity) {
                    it->quantity -= a.quantity;
                } else {
                    lines_.erase(it);
                }
                std::ostringstream os;
                os << "Undid ADD of " << a.quantity << " x " << a.name;
                message = os.str();
                return true;
            }
        }
    }
    message = "Action could not be undone.";
    return false;
}

void OrderManager::clear() {
    lines_.clear();
    stack_.clear();
}

double OrderManager::subtotal() const {
    double s = 0.0;
    for (const auto& l : lines_) s += l.unitPrice * l.quantity;
    return s;
}

double OrderManager::tax(double rate) const { return subtotal() * rate; }

double OrderManager::total(double rate) const { return subtotal() + tax(rate); }
