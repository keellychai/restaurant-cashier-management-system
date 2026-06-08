# Restaurant Cashier Management System

A console-based C++17 case study that demonstrates the practical use of six
classical data structures (Trie, Linked List, Queue, Stack, Binary Search
Tree, Hash Table) to run a small restaurant cashier and order-management
workflow.

## Build & run

```
g++ *.cpp -o RestaurantCashierSystem
./RestaurantCashierSystem
```

A C++17 compiler is required. All data structures are hand-written on top of
raw pointers and primitives — only `std::vector`, `std::string`, `std::list`
(for hash-table buckets), and `std::unordered_map` (for the trie's per-node
child map) are reused from the standard library.

## Files

| File | Purpose |
| ---- | ------- |
| `MenuItem.h`                                       | Shared menu-item POD |
| `LinkedList.h` / `LinkedList.cpp`                  | Singly linked list of menu items |
| `Trie.h` / `Trie.cpp`                              | Prefix tree for name search & auto-complete |
| `Queue.h` / `Queue.cpp`                            | FIFO customer waiting queue |
| `Stack.h` / `Stack.cpp`                            | Generic LIFO stack (undo / history) |
| `BST.h` / `BST.cpp`                                | Binary search tree keyed by transaction id |
| `HashTable.h` / `HashTable.cpp`                    | Separate-chaining hash map keyed by item id |
| `MenuManager.h` / `MenuManager.cpp`                | Menu CRUD; ties list + trie + hash together |
| `OrderManager.h` / `OrderManager.cpp`              | Current order, undo stack, customer queue |
| `TransactionManager.h` / `TransactionManager.cpp`  | Persists transactions in the BST + history stack |
| `main.cpp`                                         | Console UI, performance benchmark |
| `REPORT.md`                                        | Full case-study report (introduction → conclusion) |
| `SAMPLE_OUTPUT.md`                                 | Captured program runs |

## Main menu

```
1.  Manage Menu
2.  Search Menu (Trie)
3.  Customer Queue
4.  Create Order
5.  Undo Last Order Action
6.  Process Payment
7.  Print Receipt
8.  Transaction History
9.  Transaction Report (BST)
10. Performance Analysis
11. Exit
```

## Highlights

- Full CRUD on menu items via the `MenuManager` façade.
- 32 seeded menu items across Food, Drinks and Desserts categories.
- Trie auto-complete with prefix search (case-insensitive).
- BST transaction report (in-order traversal yields ascending id order).
- Hash table O(1) average-case lookup by item id with separate chaining and
  automatic rehashing.
- Built-in micro-benchmark (option 10) that times Trie vs BST vs Hash on
  synthetic datasets, prints load factor / collisions / BST height and the
  standard complexity table.

See [`REPORT.md`](REPORT.md) for the full write-up and
[`SAMPLE_OUTPUT.md`](SAMPLE_OUTPUT.md) for captured runs.
