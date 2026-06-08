#ifndef BST_H
#define BST_H

#include <string>
#include <vector>
#include <utility>

struct TransactionLine {
    int itemId;
    std::string name;
    double unitPrice;
    int quantity;
};

struct Transaction {
    int id;
    int customerTicket;
    std::string customerName;
    std::string timestamp;
    std::vector<TransactionLine> items;
    double subtotal;
    double tax;
    double total;
    std::string paymentMethod;

    Transaction() : id(0), customerTicket(0), subtotal(0), tax(0), total(0) {}
};

struct BSTNode {
    Transaction data;
    BSTNode* left;
    BSTNode* right;
    explicit BSTNode(const Transaction& t) : data(t), left(nullptr), right(nullptr) {}
};

class TransactionBST {
public:
    TransactionBST();
    ~TransactionBST();

    TransactionBST(const TransactionBST&) = delete;
    TransactionBST& operator=(const TransactionBST&) = delete;

    void insert(const Transaction& t);
    const Transaction* search(int id) const;
    bool remove(int id);

    std::vector<Transaction> inorder() const;
    int size() const { return size_; }
    int height() const;

private:
    BSTNode* root_;
    int size_;

    BSTNode* insertRec(BSTNode* node, const Transaction& t);
    const BSTNode* searchRec(const BSTNode* node, int id) const;
    BSTNode* removeRec(BSTNode* node, int id, bool& removed);
    BSTNode* minNode(BSTNode* node);
    void inorderRec(const BSTNode* node, std::vector<Transaction>& out) const;
    int heightRec(const BSTNode* node) const;
    void destroy(BSTNode* node);
};

#endif
