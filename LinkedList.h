#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "MenuItem.h"
#include <vector>

struct LLNode {
    MenuItem data;
    LLNode* next;
    explicit LLNode(const MenuItem& m) : data(m), next(nullptr) {}
};

class LinkedList {
public:
    LinkedList();
    ~LinkedList();

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void append(const MenuItem& item);
    bool remove(int id);
    MenuItem* find(int id);
    const MenuItem* find(int id) const;
    bool update(int id, const std::string& name, const std::string& category, double price);
    std::vector<MenuItem> toVector() const;
    int size() const { return size_; }
    LLNode* head() const { return head_; }

private:
    LLNode* head_;
    int size_;
    void clear();
};

#endif
