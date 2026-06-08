#include "HashTable.h"

namespace {
int nextPrime(int n) {
    if (n < 2) return 2;
    while (true) {
        bool prime = true;
        for (int i = 2; i * i <= n; ++i) {
            if (n % i == 0) { prime = false; break; }
        }
        if (prime) return n;
        ++n;
    }
}
}

MenuHashTable::MenuHashTable(int buckets) : size_(0), table_(buckets) {}

int MenuHashTable::indexOf(int key) const {
    // Knuth multiplicative-style hash for ints, modulo bucket count.
    unsigned int h = static_cast<unsigned int>(key) * 2654435761u;
    return static_cast<int>(h % static_cast<unsigned int>(table_.size()));
}

void MenuHashTable::insert(const MenuItem& item) {
    rehashIfNeeded();
    int idx = indexOf(item.id);
    for (auto& m : table_[idx]) {
        if (m.id == item.id) { m = item; return; }
    }
    table_[idx].push_back(item);
    ++size_;
}

MenuItem* MenuHashTable::find(int id) {
    int idx = indexOf(id);
    for (auto& m : table_[idx]) {
        if (m.id == id) return &m;
    }
    return nullptr;
}

const MenuItem* MenuHashTable::find(int id) const {
    int idx = indexOf(id);
    for (const auto& m : table_[idx]) {
        if (m.id == id) return &m;
    }
    return nullptr;
}

bool MenuHashTable::remove(int id) {
    int idx = indexOf(id);
    auto& bucket = table_[idx];
    for (auto it = bucket.begin(); it != bucket.end(); ++it) {
        if (it->id == id) {
            bucket.erase(it);
            --size_;
            return true;
        }
    }
    return false;
}

double MenuHashTable::loadFactor() const {
    if (table_.empty()) return 0.0;
    return static_cast<double>(size_) / static_cast<double>(table_.size());
}

int MenuHashTable::collisions() const {
    int c = 0;
    for (const auto& b : table_) {
        if (b.size() > 1) c += static_cast<int>(b.size()) - 1;
    }
    return c;
}

void MenuHashTable::rehashIfNeeded() {
    if (loadFactor() < 0.75) return;
    int newBuckets = nextPrime(static_cast<int>(table_.size()) * 2 + 1);
    std::vector<std::list<MenuItem>> newTable(newBuckets);
    auto oldTable = std::move(table_);
    table_ = std::move(newTable);
    size_ = 0;
    for (auto& bucket : oldTable) {
        for (auto& item : bucket) insert(item);
    }
}
