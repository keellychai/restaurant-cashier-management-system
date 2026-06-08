#include "BST.h"
#include <algorithm>

TransactionBST::TransactionBST() : root_(nullptr), size_(0) {}

TransactionBST::~TransactionBST() { destroy(root_); }

void TransactionBST::destroy(BSTNode* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

void TransactionBST::insert(const Transaction& t) {
    root_ = insertRec(root_, t);
}

BSTNode* TransactionBST::insertRec(BSTNode* node, const Transaction& t) {
    if (!node) {
        ++size_;
        return new BSTNode(t);
    }
    if (t.id < node->data.id) node->left = insertRec(node->left, t);
    else if (t.id > node->data.id) node->right = insertRec(node->right, t);
    else node->data = t; // overwrite duplicate id
    return node;
}

const Transaction* TransactionBST::search(int id) const {
    const BSTNode* n = searchRec(root_, id);
    return n ? &n->data : nullptr;
}

const BSTNode* TransactionBST::searchRec(const BSTNode* node, int id) const {
    if (!node) return nullptr;
    if (id == node->data.id) return node;
    if (id < node->data.id) return searchRec(node->left, id);
    return searchRec(node->right, id);
}

BSTNode* TransactionBST::minNode(BSTNode* node) {
    while (node && node->left) node = node->left;
    return node;
}

bool TransactionBST::remove(int id) {
    bool removed = false;
    root_ = removeRec(root_, id, removed);
    if (removed) --size_;
    return removed;
}

BSTNode* TransactionBST::removeRec(BSTNode* node, int id, bool& removed) {
    if (!node) return nullptr;
    if (id < node->data.id) {
        node->left = removeRec(node->left, id, removed);
    } else if (id > node->data.id) {
        node->right = removeRec(node->right, id, removed);
    } else {
        removed = true;
        if (!node->left) {
            BSTNode* r = node->right;
            delete node;
            return r;
        } else if (!node->right) {
            BSTNode* l = node->left;
            delete node;
            return l;
        } else {
            BSTNode* succ = minNode(node->right);
            node->data = succ->data;
            bool tmp = false;
            node->right = removeRec(node->right, succ->data.id, tmp);
        }
    }
    return node;
}

void TransactionBST::inorderRec(const BSTNode* node, std::vector<Transaction>& out) const {
    if (!node) return;
    inorderRec(node->left, out);
    out.push_back(node->data);
    inorderRec(node->right, out);
}

std::vector<Transaction> TransactionBST::inorder() const {
    std::vector<Transaction> out;
    out.reserve(size_);
    inorderRec(root_, out);
    return out;
}

int TransactionBST::height() const { return heightRec(root_); }

int TransactionBST::heightRec(const BSTNode* node) const {
    if (!node) return 0;
    return 1 + std::max(heightRec(node->left), heightRec(node->right));
}
