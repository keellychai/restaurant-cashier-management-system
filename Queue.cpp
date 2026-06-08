#include "Queue.h"

CustomerQueue::CustomerQueue() : head_(nullptr), tail_(nullptr), size_(0) {}

CustomerQueue::~CustomerQueue() {
    while (head_) {
        QNode* n = head_->next;
        delete head_;
        head_ = n;
    }
}

void CustomerQueue::enqueue(const Customer& c) {
    QNode* node = new QNode(c);
    if (!tail_) {
        head_ = tail_ = node;
    } else {
        tail_->next = node;
        tail_ = node;
    }
    ++size_;
}

bool CustomerQueue::dequeue(Customer& out) {
    if (!head_) return false;
    QNode* n = head_;
    out = n->data;
    head_ = n->next;
    if (!head_) tail_ = nullptr;
    delete n;
    --size_;
    return true;
}

bool CustomerQueue::front(Customer& out) const {
    if (!head_) return false;
    out = head_->data;
    return true;
}

std::vector<Customer> CustomerQueue::toVector() const {
    std::vector<Customer> out;
    out.reserve(size_);
    for (QNode* cur = head_; cur; cur = cur->next) out.push_back(cur->data);
    return out;
}
