#ifndef ORDERMANAGER_H
#define ORDERMANAGER_H

#include "MenuItem.h"
#include "Stack.h"
#include "Queue.h"
#include "MenuManager.h"
#include <vector>
#include <string>

struct OrderLine {
    int itemId;
    std::string name;
    double unitPrice;
    int quantity;
};

class OrderManager {
public:
    explicit OrderManager(MenuManager& mm);

    bool addItem(int itemId, int qty);
    bool undoLast(std::string& message);
    void clear();

    double subtotal() const;
    double tax(double rate = 0.10) const;
    double total(double rate = 0.10) const;

    const std::vector<OrderLine>& lines() const { return lines_; }
    const ActionStack& actions() const { return stack_; }

    CustomerQueue& queue() { return queue_; }
    const CustomerQueue& queue() const { return queue_; }

    void setCurrentCustomer(const Customer& c) { currentCustomer_ = c; hasCustomer_ = true; }
    bool hasCustomer() const { return hasCustomer_; }
    const Customer& currentCustomer() const { return currentCustomer_; }
    void resetCustomer() { hasCustomer_ = false; currentCustomer_ = Customer(); }

    int nextTicket() { return nextTicket_++; }

private:
    MenuManager& mm_;
    std::vector<OrderLine> lines_;
    ActionStack stack_;
    CustomerQueue queue_;
    Customer currentCustomer_;
    bool hasCustomer_;
    int nextTicket_;
};

#endif
