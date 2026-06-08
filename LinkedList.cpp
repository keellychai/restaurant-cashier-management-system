#include "LinkedList.h"

LinkedList::LinkedList() : head_(nullptr), size_(0) {}

LinkedList::~LinkedList() { clear(); }

void LinkedList::clear() {
    LLNode* cur = head_;
    while (cur) {
        LLNode* nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    head_ = nullptr;
    size_ = 0;
}

void LinkedList::append(const MenuItem& item) {
    LLNode* node = new LLNode(item);
    if (!head_) {
        head_ = node;
    } else {
        LLNode* cur = head_;
        while (cur->next) cur = cur->next;
        cur->next = node;
    }
    ++size_;
}

bool LinkedList::remove(int id) {
    LLNode* cur = head_;
    LLNode* prev = nullptr;
    while (cur) {
        if (cur->data.id == id) {
            if (prev) prev->next = cur->next;
            else head_ = cur->next;
            delete cur;
            --size_;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

MenuItem* LinkedList::find(int id) {
    for (LLNode* cur = head_; cur; cur = cur->next) {
        if (cur->data.id == id) return &cur->data;
    }
    return nullptr;
}

const MenuItem* LinkedList::find(int id) const {
    for (LLNode* cur = head_; cur; cur = cur->next) {
        if (cur->data.id == id) return &cur->data;
    }
    return nullptr;
}

bool LinkedList::update(int id, const std::string& name, const std::string& category, double price) {
    MenuItem* m = find(id);
    if (!m) return false;
    m->name = name;
    m->category = category;
    m->price = price;
    return true;
}

std::vector<MenuItem> LinkedList::toVector() const {
    std::vector<MenuItem> out;
    out.reserve(size_);
    for (LLNode* cur = head_; cur; cur = cur->next) out.push_back(cur->data);
    return out;
}
