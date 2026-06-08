#ifndef STACK_H
#define STACK_H

#include <string>
#include <vector>

struct OrderAction {
    std::string type;       // "ADD"
    int itemId;
    int quantity;
    double unitPrice;
    std::string name;
    OrderAction() : itemId(0), quantity(0), unitPrice(0.0) {}
};

template <typename T>
struct SNode {
    T data;
    SNode* next;
    explicit SNode(const T& d) : data(d), next(nullptr) {}
};

template <typename T>
class Stack {
public:
    Stack() : top_(nullptr), size_(0) {}
    ~Stack() { clear(); }

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(const T& v) {
        SNode<T>* n = new SNode<T>(v);
        n->next = top_;
        top_ = n;
        ++size_;
    }

    bool pop(T& out) {
        if (!top_) return false;
        SNode<T>* n = top_;
        out = n->data;
        top_ = n->next;
        delete n;
        --size_;
        return true;
    }

    bool peek(T& out) const {
        if (!top_) return false;
        out = top_->data;
        return true;
    }

    bool empty() const { return top_ == nullptr; }
    int size() const { return size_; }

    void clear() {
        while (top_) {
            SNode<T>* n = top_->next;
            delete top_;
            top_ = n;
        }
        size_ = 0;
    }

    std::vector<T> toVector() const {
        std::vector<T> out;
        out.reserve(size_);
        for (SNode<T>* c = top_; c; c = c->next) out.push_back(c->data);
        return out;
    }

private:
    SNode<T>* top_;
    int size_;
};

using ActionStack = Stack<OrderAction>;
using IntStack = Stack<int>;

#endif
