# Sample Program Output

These transcripts were produced by the actual binary
(`g++ -std=c++17 *.cpp -o RestaurantCashierSystem`). Prompt lines are
shown together with the input that produced them.

---

## 1. Startup and main menu

```
Welcome to the Restaurant Cashier Management System.
Seeded with 32 menu items.

===== RESTAURANT CASHIER MANAGEMENT SYSTEM =====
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
Choice: _
```

---

## 2. Manage Menu — view all (Linked List traversal + Hash Table backing)

```
===== MANAGE MENU =====
1. Add menu item
2. View all menu items
3. View item by ID
4. Update menu item
5. Delete menu item
6. View by category
7. Back
Choice: 2
ID   Name                        Category         Price
-------------------------------------------------------
1    Fried Rice                  Food              8.50
2    Fried Chicken               Food              9.90
3    French Fries                Food              5.50
4    Grilled Chicken             Food             12.00
5    Beef Burger                 Food             14.00
6    Cheese Burger               Food             13.50
7    Chicken Burger              Food             12.50
8    Spaghetti Bolognese         Food             15.00
9    Pizza Margherita            Food             18.00
10   Pizza Pepperoni             Food             20.00
11   Chicken Wings               Food             11.00
12   Caesar Salad                Food             10.00
13   Garlic Bread                Food              6.50
14   Mushroom Soup               Food              7.00
15   Nasi Lemak                  Food              8.00
16   Mee Goreng                  Food              7.50
17   Coca Cola                   Drinks            3.50
18   Orange Juice                Drinks            5.00
19   Apple Juice                 Drinks            5.00
20   Iced Tea                    Drinks            3.00
21   Hot Coffee                  Drinks            4.50
22   Iced Coffee                 Drinks            5.50
23   Mineral Water               Drinks            2.00
24   Lemonade                    Drinks            4.00
25   Strawberry Milkshake        Drinks            7.00
26   Chocolate Cake              Desserts          8.00
27   Cheesecake                  Desserts          9.00
28   Vanilla Ice Cream           Desserts          5.00
29   Tiramisu                    Desserts         10.00
30   Brownie                     Desserts          6.00
31   Apple Pie                   Desserts          7.50
32   Mango Pudding               Desserts          6.50
```

---

## 3. Manage Menu — CRUD walkthrough

### 3.1 Create

```
Choice: 1
Name: Truffle Pasta
Category (Food/Drinks/Desserts): Food
Price: 22.00
Added with ID 33.
```

### 3.2 Read by id (Hash Table lookup)

```
Choice: 3
Item ID: 33
ID   Name                        Category         Price
-------------------------------------------------------
33   Truffle Pasta               Food             22.00
```

### 3.3 Update

```
Choice: 4
Item ID: 33
Current: Truffle Pasta | Food | 22
New name: Truffle Pasta Deluxe
New category: Food
New price: 25
Updated.
```

### 3.4 Delete

```
Choice: 5
Item ID to delete: 33
Deleted.
```

---

## 4. Search Menu (Trie) — prefix and auto-complete

```
===== SEARCH MENU (TRIE) =====
Enter prefix (e.g. 'fri'): fri
Suggestions for 'fri':
ID   Name                        Category         Price
-------------------------------------------------------
2    Fried Chicken               Food              9.90
1    Fried Rice                  Food              8.50
```

```
Enter prefix (e.g. 'fri'): pizza
Suggestions for 'pizza':
ID   Name                        Category         Price
-------------------------------------------------------
9    Pizza Margherita            Food             18.00
10   Pizza Pepperoni             Food             20.00
```

```
Enter prefix (e.g. 'fri'): ice
Suggestions for 'ice':
ID   Name                        Category         Price
-------------------------------------------------------
22   Iced Coffee                 Drinks            5.50
20   Iced Tea                    Drinks            3.00
```

The trie does true *prefix* matching. `ice` finds `Iced Coffee` and
`Iced Tea`; it does not match `Vanilla Ice Cream`, whose prefix is
`vani`.

---

## 5. Customer Queue (FIFO)

```
===== CUSTOMER QUEUE =====
Queue size: 0
1. Add customer to queue
...
Choice: 1
Customer name: Alice
Added Alice with ticket #1.

Choice: 1
Customer name: Bob
Added Bob with ticket #2.

Choice: 2
  #1  Alice
  #2  Bob

Choice: 3
Front: #1 Alice

Choice: 4
Removed: #1 Alice
```

---

## 6. Create Order and Undo (Stack)

```
===== CREATE ORDER =====
Now serving #2 Bob

Current order:
  (empty)

1. Add item by ID
2. Add item by name (trie lookup)
3. Show menu
4. Done
Choice: 1
Item ID: 1
Quantity: 2
Added.

Current order:
  2 x Fried Rice @ 8.50 = 17.00
  Subtotal: 17.00  Tax: 1.70  Total: 18.70

Choice: 1
Item ID: 22
Quantity: 1
Added.

Current order:
  2 x Fried Rice @ 8.50 = 17.00
  1 x Iced Coffee @ 5.50 = 5.50
  Subtotal: 22.50  Tax: 2.25  Total: 24.75

Choice: 4
```

```
===== UNDO LAST ORDER ACTION =====
Undid ADD of 1 x Iced Coffee
```

---

## 7. Process Payment and Receipt

```
===== PROCESS PAYMENT =====
Subtotal: 17.00
Tax:      1.70
Total:    18.70
Payment method (Cash/Card/EWallet): Cash
Payment recorded. Transaction ID: 1001
```

```
===== PRINT RECEIPT =====

      RESTAURANT CASHIER RECEIPT
========================================
Transaction ID : 1001
Timestamp      : 2026-06-08 13:25:01
Customer       : Bob (#2)
Payment Method : Cash
----------------------------------------
Item                  Qty   Unit   Total
----------------------------------------
Fried Rice              2   8.50   17.00
----------------------------------------
Subtotal                            17.00
Tax (10%)                            1.70
GRAND TOTAL                         18.70
========================================
        Thank you, come again!
```

---

## 8. Transaction History (Stack — most recent first)

```
===== TRANSACTION HISTORY (STACK — most recent first) =====
  TXN 1003  2026-06-08 13:31:09  Charlie  RM 32.25  (Card)
  TXN 1002  2026-06-08 13:27:46  Walk-in  RM 18.00  (Card)
  TXN 1001  2026-06-08 13:25:01  Bob      RM 17.00  (Cash)
```

Because the history is a LIFO stack, the most recent transaction is at
the top — exactly the order a cashier wants to navigate "back through
recent receipts".

---

## 9. Transaction Report (BST in-order traversal)

```
===== TRANSACTION REPORT (BST IN-ORDER BY ID) =====
TXN     Timestamp             Customer            Total   Payment
----------------------------------------------------------------------
1001    2026-06-08 13:25:01   Bob                 17.00   Cash
1002    2026-06-08 13:27:46   Walk-in             18.00   Card
1003    2026-06-08 13:31:09   Charlie             32.25   Card
----------------------------------------------------------------------
Transactions: 3    BST height: 2    Grand total: RM 67.25

Search a transaction by ID (-1 to skip): 1001
```

(In-order traversal of the BST yields ids in ascending order without an
explicit sort step.)

---

## 10. Performance Analysis (option 10)

Run with **N = 2000 synthetic items, M = 2000 queries** in the project
container:

```
===== PERFORMANCE ANALYSIS =====
Dataset size N (default 5000): 2000
Number of search queries M (default 5000): 2000

Building structures with N = 2000 items...

--- Results ---
N = 2000, M = 2000 queries

Structure         Build (us)   Search (us)      Avg (us)      Hits
------------------------------------------------------------------
Trie                   15096          2911         1.456      2000
BST                     3225           292         0.146      2000
HashTable               1646           113         0.057      2000

BST height: 23 (ideal ~11)
Hash load factor: 0.714    Collisions: 152
Trie nodes: 6754

Complexity summary
                  Search     Insert     Delete    Memory
  Trie            O(L)       O(L)       O(L)      O(N*L*alpha)
  BST (balanced)  O(log N)   O(log N)   O(log N)  O(N)
  BST (worst)     O(N)       O(N)       O(N)      O(N)
  HashTable avg   O(1)       O(1)       O(1)      O(N)
  HashTable worst O(N)       O(N)       O(N)      O(N)
  (L = key length, N = number of items)
```

Run with **N = 5000, M = 5000**:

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

Observations:

- The **hash table is the fastest searcher** by a wide margin
  (about 2× the BST, ~16× the trie).
- The **BST**, even at roughly 2× its ideal height because of
  randomised insertion order, is still competitive.
- The **trie's** raw search time is the highest because each query
  walks a ~20-character path through an `unordered_map` per node —
  but the trie is the *only* structure here capable of prefix
  search and auto-complete (used by main-menu option 2).

See [`REPORT.md`](REPORT.md) §9 for the full analysis and reasoning.
