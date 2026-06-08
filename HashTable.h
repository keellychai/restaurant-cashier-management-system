#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "MenuItem.h"
#include <vector>
#include <list>

class MenuHashTable {
public:
    explicit MenuHashTable(int buckets = 53);

    void insert(const MenuItem& item);
    MenuItem* find(int id);
    const MenuItem* find(int id) const;
    bool remove(int id);

    int size() const { return size_; }
    int bucketCount() const { return static_cast<int>(table_.size()); }
    double loadFactor() const;
    int collisions() const;

private:
    int size_;
    std::vector<std::list<MenuItem>> table_;
    int indexOf(int key) const;
    void rehashIfNeeded();
};

#endif
