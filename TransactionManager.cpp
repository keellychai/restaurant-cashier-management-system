#include "TransactionManager.h"
#include <ctime>
#include <sstream>
#include <iomanip>

namespace {
std::string nowTimestamp() {
    std::time_t t = std::time(nullptr);
    std::tm* lt = std::localtime(&t);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", lt);
    return std::string(buf);
}
}

TransactionManager::TransactionManager() : nextId_(1001) {}

Transaction TransactionManager::createFromOrder(OrderManager& om, const std::string& paymentMethod) {
    Transaction t;
    t.id = nextId_++;
    t.timestamp = nowTimestamp();
    if (om.hasCustomer()) {
        t.customerTicket = om.currentCustomer().ticket;
        t.customerName = om.currentCustomer().name;
    } else {
        t.customerTicket = 0;
        t.customerName = "Walk-in";
    }
    for (const auto& l : om.lines()) {
        TransactionLine tl;
        tl.itemId = l.itemId;
        tl.name = l.name;
        tl.unitPrice = l.unitPrice;
        tl.quantity = l.quantity;
        t.items.push_back(tl);
    }
    t.subtotal = om.subtotal();
    t.tax = om.tax();
    t.total = om.total();
    t.paymentMethod = paymentMethod;

    bst_.insert(t);
    history_.push(t.id);
    return t;
}

const Transaction* TransactionManager::find(int id) const {
    return bst_.search(id);
}

std::vector<Transaction> TransactionManager::all() const {
    return bst_.inorder();
}

bool TransactionManager::peekTop(int& id) const {
    return history_.peek(id);
}

bool TransactionManager::popTop(int& id) {
    return history_.pop(id);
}
