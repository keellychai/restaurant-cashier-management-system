#ifndef QUEUE_H
#define QUEUE_H

#include <string>
#include <vector>

struct Customer {
    int ticket;
    std::string name;
    Customer() : ticket(0) {}
    Customer(int t, const std::string& n) : ticket(t), name(n) {}
};

struct QNode {
    Customer data;
    QNode* next;
    explicit QNode(const Customer& c) : data(c), next(nullptr) {}
};

class CustomerQueue {
public:
    CustomerQueue();
    ~CustomerQueue();

    CustomerQueue(const CustomerQueue&) = delete;
    CustomerQueue& operator=(const CustomerQueue&) = delete;

    void enqueue(const Customer& c);
    bool dequeue(Customer& out);
    bool front(Customer& out) const;
    bool empty() const { return size_ == 0; }
    int size() const { return size_; }
    std::vector<Customer> toVector() const;

private:
    QNode* head_;
    QNode* tail_;
    int size_;
};

#endif
