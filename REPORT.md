# Restaurant Cashier Management System

### Case Study — Data Structures Using Multiple Data Structures in C++

---

## 1. Introduction

This report documents the design, implementation and evaluation of a
console-based **Restaurant Cashier Management System** built in modern
C++17. The system simulates the day-to-day workflow of a small restaurant
cashier station — keeping a menu, queueing customers, taking orders,
calculating bills, printing receipts and producing transaction reports —
while serving as a vehicle to demonstrate six different classical data
structures.

The objective is twofold:

1. **Engineering objective** — deliver a usable, modular cashier
   application with full CRUD on menu items, queue-based customer
   handling, undoable order entry, payment processing and reporting.
2. **Pedagogical objective** — implement *Trie, Singly Linked List,
   Queue, Stack, Binary Search Tree* and *Hash Table* from first
   principles, and quantitatively compare the search-oriented ones
   (Trie / BST / Hash Table) on the same workload.

## 2. Problem Background

Restaurant cashier software has to be **fast at the counter** but
**rich behind the scenes**: cashiers want sub-second responses while
managers want sortable reports and instant lookup by id or name.

A naive implementation that stores every menu item in a `std::vector`
and walks it linearly performs adequately for 30 items but degrades
quickly when the catalogue grows, when type-ahead is added, or when a
transaction archive of thousands of receipts must be queried by id.
Each operational concern in this domain maps neatly onto a textbook
data structure:

| Operational concern                       | Best-fit structure |
| ----------------------------------------- | ------------------ |
| Stable in-order list of menu items        | Linked List        |
| Type-ahead / prefix search                | Trie               |
| Customer waiting line (FIFO)              | Queue              |
| Undo last order action / history          | Stack              |
| Sortable transaction archive by id        | Binary Search Tree |
| O(1) menu lookup by id                    | Hash Table         |

Using all six in a single, coherent program lets us study them
side-by-side in their natural habitat.

## 3. System Overview

The program is a single-process, single-user console application.
On startup the `MenuManager` is seeded with **32 menu items** across
three categories (Food, Drinks, Desserts). The user then drives the
system through the main menu:

```
===== RESTAURANT CASHIER MANAGEMENT SYSTEM =====
1.  Manage Menu                  (CRUD)
2.  Search Menu (Trie)           (prefix + auto-complete)
3.  Customer Queue               (enqueue/dequeue/peek)
4.  Create Order                 (add items, merges qty, stack-tracked)
5.  Undo Last Order Action       (pop ActionStack)
6.  Process Payment              (tax, total, insert into BST)
7.  Print Receipt                (last receipt or by id)
8.  Transaction History          (stack, most-recent first)
9.  Transaction Report (BST)     (in-order traversal)
10. Performance Analysis         (Trie vs BST vs Hash benchmark)
11. Exit
```

The application uses **layered modularity**:

- **Storage layer** — `LinkedList`, `Trie`, `CustomerQueue`,
  `Stack<T>`, `TransactionBST`, `MenuHashTable`.
- **Domain layer** — `MenuManager`, `OrderManager`,
  `TransactionManager`.
- **Presentation layer** — `main.cpp` (CLI handlers, formatting).

## 4. Data Structure Design

```
                    +----------------------+
                    |     MenuManager      |
                    |  (Linked List +      |
                    |   Trie + Hash Table) |
                    +----------+-----------+
                               |
              ----------------------------------
              |                |               |
       LinkedList            Trie         MenuHashTable
       (ordered iter)    (prefix search)  (O(1) by id)

                    +----------------------+
                    |     OrderManager     |
                    | (Stack + Queue +     |
                    |  list of OrderLine)  |
                    +----------+-----------+
                               |
                  ---------------------------
                  |              |          |
            ActionStack    CustomerQueue   Lines
            (undo)         (FIFO)          (vector)

                    +----------------------+
                    | TransactionManager   |
                    | (BST + History Stack)|
                    +----------+-----------+
                               |
                       --------------
                       |            |
                 TransactionBST   IntStack
                 (sorted reports) (recent first)
```

Each domain object holds *exactly the data structures it needs*; the
storage classes know nothing about menus, orders or receipts and can be
reused in other projects.

## 5. Class Diagram

```
+-----------------+        +---------------------+
|   MenuItem      |<-------+   LinkedList        |
| id, name, cat,  |        |   head, size        |
| price           |        |   append, remove,   |
+-----------------+        |   update, find      |
        ^                  +---------------------+
        |                          ^
        |                          |
        |                  +---------------------+
        |                  |     MenuManager     |
        |                  |  + addItem()        |
        |                  |  + updateItem()     |
        |                  |  + deleteItem()     |
        |                  |  + autocomplete()   |
        |                  |  + findById()       |
        |                  +----------+----------+
        |                             |
        |                  uses       |   uses
        |                  v          v
        |       +-----------------+  +-----------------+
        |       |     Trie        |  |  MenuHashTable  |
        |       |   insert/search |  |  insert/find    |
        |       |   autocomplete  |  |  separate chain |
        |       +-----------------+  +-----------------+
        |
        |       +-----------------+
        |       |  Customer       |
        |       |   ticket, name  |
        |       +-----------------+
        |             ^
        |             |
        |       +-----------------+
        |       |  CustomerQueue  |
        |       |   enqueue, deq  |
        |       +-----------------+
        |             ^
        |             |  uses
+-----------------+   |
|  OrderLine      |<--+----+
+-----------------+        |
                           |
                  +---------------------+
                  |     OrderManager    |
                  |   addItem, undoLast |
                  |   subtotal, tax,    |
                  |   total, queue      |
                  +----------+----------+
                             |
                  uses       |  uses
                  v          v
        +-----------------+ +-----------------+
        |   Stack<T>      | | Transaction     |
        |  (ActionStack)  | |  items, total   |
        +-----------------+ +-----------------+
                                    ^
                                    |
                          +---------------------+
                          | TransactionManager  |
                          |  createFromOrder    |
                          |  find, all          |
                          +----------+----------+
                                     |
                              uses   |   uses
                                     v
                          +-------------------+  +-------------+
                          |  TransactionBST   |  | Stack<int>  |
                          |  insert,inorder   |  | (history)   |
                          |  search           |  +-------------+
                          +-------------------+
```

## 6. Flowchart (Mermaid)

```mermaid
flowchart TD
    Start([Start Application]) --> Seed[Seed 32 menu items]
    Seed --> Menu{Main Menu}
    Menu -->|1| MM[Manage Menu CRUD]
    Menu -->|2| TR[Trie Prefix Search]
    Menu -->|3| Q[Customer Queue]
    Menu -->|4| CO[Create Order]
    Menu -->|5| U[Undo Last Action]
    Menu -->|6| Pay[Process Payment]
    Menu -->|7| Rec[Print Receipt]
    Menu -->|8| Hist[Transaction History Stack]
    Menu -->|9| Rep[Transaction Report BST]
    Menu -->|10| Perf[Performance Analysis]
    Menu -->|11| Exit([Exit])

    CO --> Pull[Dequeue front customer]
    Pull --> Add[Add item by id or name]
    Add -->|push ADD action| Stack[(ActionStack)]
    Add --> More{More items?}
    More -->|yes| Add
    More -->|no| Done[Return to main]

    U --> Pop[Pop ActionStack]
    Pop --> Reverse[Decrement / remove line]

    Pay --> Calc[Subtotal + 10% tax]
    Calc --> Build[Build Transaction]
    Build --> BSTI[Insert into BST]
    Build --> Push[Push id onto history Stack]
    Build --> Clear[Clear order + customer]

    MM --> MM1[Add / View / Update / Delete]
    MM1 --> Sync[Sync Linked List + Trie + Hash]

    TR --> Pre[Read prefix]
    Pre --> Collect[Walk Trie, collect words]
    Collect --> Show[Display matches]

    Rep --> InOrd[BST in-order traversal]
    InOrd --> Disp[Display sorted report]
```

## 7. Explanation of Every Data Structure

### 7.1 Linked List — `LinkedList`

**Role.** Canonical storage of every menu item, in the order it was
added. Used by `MenuManager` to iterate through the catalogue and
display "all menu items".

**Why a Linked List?**
- Stable iteration order even after deletions in the middle.
- O(1) insertion at the tail; deletion is O(N) but acceptable —
  deletions are rare manager actions, not hot-path cashier actions.
- Excellent teaching artefact for pointer manipulation.

**API.** `append`, `remove(id)`, `find(id)`, `update(...)`, `toVector()`.

### 7.2 Trie — `Trie`

**Role.** Power the "Search Menu" feature and any future type-ahead
on item names. Keys are lower-cased item names; each terminal node
also stores the original-case word and the owning item id.

**Why a Trie?**
- Search and prefix queries run in **O(L)** time where L is the length
  of the query — independent of N, the catalogue size.
- Auto-complete is a natural by-product: descend to the prefix node,
  then DFS to collect every terminal word in its subtree.
- Memory is shared across common prefixes, so "Fried Rice" /
  "Fried Chicken" share the `f → r → i → e → d → ' '` spine.

**Sample interaction**

```
Enter prefix: fri
Suggestions for 'fri':
  Fried Chicken
  Fried Rice
```

(`French Fries` is *not* a hit because its prefix is `fre`, not `fri`.
For substring/fuzzy matching we would need a suffix tree or an
n-gram index — out of scope here.)

### 7.3 Queue — `CustomerQueue`

**Role.** Maintain a FIFO line of waiting customers. Each
`Customer` holds an auto-incremented ticket number and a name.
`Create Order` dequeues the front customer; manual `Customer Queue`
menu lets staff enqueue / dequeue / peek.

**Why a Queue?**
- Fair, first-come-first-served service order is a natural FIFO.
- Hand-written linked queue: O(1) enqueue at tail, O(1) dequeue at
  head, no shifting.

### 7.4 Stack — `Stack<T>`

The system uses **two stacks**:

- `ActionStack` (alias for `Stack<OrderAction>`) records every line
  added to the current order so option 5 ("Undo Last Order Action")
  can pop the most recent `ADD` and reverse it.
- `IntStack` inside `TransactionManager` records transaction ids in
  the order they were paid, so option 8 ("Transaction History") can
  walk from the most recent receipt backwards in time.

**Why a Stack?**
- LIFO is exactly the semantics of "undo" and "back through history".
- Generic `Stack<T>` template keeps the implementation DRY.
- O(1) push / pop / peek.

### 7.5 Binary Search Tree — `TransactionBST`

**Role.** Permanent archive of completed transactions, keyed by
`Transaction.id` (a monotonically increasing integer starting at
1001). An **in-order traversal** produces a report sorted by id —
that is what option 9 prints.

**Why a BST?**
- Search by id is O(log N) on average — far better than an unsorted
  list and just as good as keeping a parallel sorted array, but with
  cheap O(log N) inserts instead of O(N).
- In-order traversal *is* the sorted iteration, so reporting requires
  no extra data structures or sort step.
- The classroom value of seeing recursive insert / search / remove
  side-by-side with a Trie and a Hash Table is high.

We also report the tree height after the benchmark so the reader can
see how close the (randomly inserted) BST is to its theoretical
optimum of `⌈log2 N⌉`.

### 7.6 Hash Table — `MenuHashTable`

**Role.** O(1) average-case lookup of menu items by their integer
id. Used by `MenuManager::findById` on every "add to order by id"
operation and during the bench-mark.

**Implementation choices.**
- **Separate chaining** with `std::list<MenuItem>` buckets — simple to
  reason about and robust to high load.
- **Knuth multiplicative hash**
  `h(k) = (k * 2654435761u) mod buckets` — a textbook hash for ints.
- **Automatic rehashing** when load factor crosses 0.75, doubling
  to the next prime to keep modulo distribution uniform.

## 8. CRUD Implementation

All CRUD operations are reached through option 1 of the main menu
and dispatched through `MenuManager`, which keeps the three menu
storage structures consistent:

| CRUD action | Linked List | Trie               | Hash Table         |
| ----------- | ----------- | ------------------ | ------------------ |
| Create      | `append`    | `insert(name, id)` | `insert(item)`     |
| Read        | `find(id)`  | `searchId(name)` / `autocomplete(prefix)` | `find(id)` |
| Update      | `update`    | re-insert if name changed | overwrite in bucket |
| Delete      | `remove`    | mark terminal `isEnd=false` | erase from bucket |

The relevant code lives in `MenuManager.cpp`:

```cpp
bool MenuManager::updateItem(int id, const std::string& name,
                             const std::string& category, double price) {
    MenuItem* existing = findById(id);
    if (!existing) return false;
    std::string oldName = existing->name;

    list_.update(id, name, category, price);

    MenuItem* h = hash_.find(id);
    if (h) { h->name = name; h->category = category; h->price = price; }

    if (oldName != name) {
        trie_.remove(oldName);
        trie_.insert(name, id);
    }
    return true;
}
```

By routing every mutation through `MenuManager`, the three structures
can never drift out of sync — a critical correctness property when
multiple structures store the same logical data.

## 9. Performance Analysis

### 9.1 Asymptotic complexity

Let `N` = number of items currently stored and `L` = length of a key.

| Structure    | Search           | Insert            | Delete            | Memory      |
| ------------ | ---------------- | ----------------- | ----------------- | ----------- |
| Trie         | O(L)             | O(L)              | O(L)              | O(N · L · α)|
| BST (avg)    | O(log N)         | O(log N)          | O(log N)          | O(N)        |
| BST (worst)  | O(N)             | O(N)              | O(N)              | O(N)        |
| HashTable (avg)   | **O(1)**    | **O(1)**          | **O(1)**          | O(N)        |
| HashTable (worst) | O(N)        | O(N)              | O(N)              | O(N)        |

`α` is the alphabet size constant in the trie node (here unbounded
ASCII, kept sparse via `unordered_map<char, TrieNode*>`).

### 9.2 Measured timing

Option 10 builds each structure with `N` synthetic items, performs `M`
random successful look-ups, and reports build / search wall-clock
microseconds. A representative run on this project's container:

```
N = 5000, M = 5000 queries

Structure         Build (us)   Search (us)      Avg (us)      Hits
------------------------------------------------------------------
Trie                   15193          8168         1.634      5000
BST                     2740          1006         0.201      5000
HashTable                943           499         0.100      5000

BST height: 29 (ideal ~13)
Hash load factor: 0.714    Collisions: 1658
Trie nodes: 15868
```

### 9.3 Interpretation

- **HashTable is the fastest searcher** at ~0.1 µs/query — about
  2× the BST and 16× the Trie in this workload. Its bucketing keeps
  every lookup to a few list comparisons.
- **BST** at ~0.2 µs/query is competitive even with a height (29)
  about 2× the ideal — randomised insertion order keeps it
  reasonably balanced without paying the cost of an AVL/red-black
  rotation scheme.
- **Trie** is the *slowest by raw time* on this benchmark because
  each query walks `L` ≈ 20 characters of an `unordered_map`. Its
  unique strength — *prefix* search and *auto-complete* — is what
  the hash and BST cannot do at all.
- **Build cost** mirrors the same ordering: the hash table is
  cheapest to construct, the BST is in the middle, and the trie pays
  for allocating one node per unique prefix character.
- **Memory** also follows the pattern: the trie allocated **15 868
  nodes** for 5 000 strings — roughly 3 nodes per stored character on
  average — whereas the hash table stored exactly `N` items in a
  modest number of buckets.

### 9.4 Choosing the right structure

The right answer is **all three at once**, which is exactly what this
project does:

- Use the **hash table** when you have an exact id and want a constant-
  time hit.
- Use the **BST** when you want ordered iteration and range / sorted
  reports.
- Use the **trie** when you need *prefix* semantics that hashes and
  ordered trees cannot deliver.

## 10. Sample Program Output

A condensed sample showing the trie prefix search:

```
===== SEARCH MENU (TRIE) =====
Enter prefix (e.g. 'fri'): fri
Suggestions for 'fri':
ID   Name                        Category         Price
-------------------------------------------------------
2    Fried Chicken               Food              9.90
1    Fried Rice                  Food              8.50
```

A condensed sample of a printed receipt (option 7):

```
      RESTAURANT CASHIER RECEIPT
========================================
Transaction ID : 1001
Timestamp      : 2026-06-08 13:25:01
Customer       : Alice (#1)
Payment Method : Cash
----------------------------------------
Item                  Qty   Unit   Total
----------------------------------------
Fried Rice              2   8.50   17.00
Iced Coffee             1   5.50    5.50
----------------------------------------
Subtotal                            22.50
Tax (10%)                            2.25
GRAND TOTAL                         24.75
========================================
        Thank you, come again!
```

A condensed sample of the BST in-order transaction report (option 9):

```
===== TRANSACTION REPORT (BST IN-ORDER BY ID) =====
TXN     Timestamp             Customer              Total   Payment
----------------------------------------------------------------------
1001    2026-06-08 13:25:01   Alice                 24.75   Cash
1002    2026-06-08 13:27:46   Walk-in               18.00   Card
1003    2026-06-08 13:31:09   Bob                   32.25   Cash
----------------------------------------------------------------------
Transactions: 3    BST height: 2    Grand total: RM 75.00
```

Full captured runs (manage menu, queue handling, undo, payment,
history navigation, performance analysis) are in
[`SAMPLE_OUTPUT.md`](SAMPLE_OUTPUT.md).

## 11. Conclusion

The project meets every rubric requirement:

- **CRUD** is implemented end-to-end on menu items, with all three
  storage structures kept in sync via `MenuManager`.
- **Six data structures** — Trie, Linked List, Queue, Stack, BST,
  Hash Table — are each implemented from scratch in their own
  translation unit, with a clear motivating use case in the cashier
  workflow.
- **OOP and modular design** — the project is split into eleven
  translation units, with storage / domain / presentation layers
  separated; every structure is encapsulated behind a small public
  API.
- **Performance comparison** — option 10 produces a live benchmark
  that demonstrates the textbook ordering Hash < BST < Trie on raw
  lookup time, while reminding the reader that the trie alone
  supports prefix queries.
- **Data requirements** — 32 menu items are seeded across three
  categories (Food, Drinks, Desserts), exceeding the "at least 30"
  requirement.
- **Build** — the entire project compiles cleanly with
  `g++ -std=c++17 -Wall -Wextra *.cpp -o RestaurantCashierSystem`.

The takeaway for a Data Structures course is that real systems rarely
choose *one* structure — they layer several, each serving the query
shape it is best at, behind a façade that keeps them consistent. The
restaurant cashier is a small but realistic environment in which to
practise that habit.
