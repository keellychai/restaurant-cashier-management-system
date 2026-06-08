#ifndef TRANSACTIONMANAGER_H
#define TRANSACTIONMANAGER_H

#include "BST.h"
#include "Stack.h"
#include "OrderManager.h"
#include <vector>
#include <string>

class TransactionManager {
public:
    TransactionManager();

    Transaction createFromOrder(OrderManager& om, const std::string& paymentMethod);

    const Transaction* find(int id) const;
    std::vector<Transaction> all() const;
    int count() const { return bst_.size(); }

    // Stack-backed navigation through transaction history (most-recent first).
    bool peekTop(int& id) const;
    bool popTop(int& id);
    const std::vector<int> historyOrder() const { return history_.toVector(); }

    TransactionBST& bst() { return bst_; }
    const TransactionBST& bst() const { return bst_; }

private:
    TransactionBST bst_;
    IntStack history_;
    int nextId_;
};

#endif
