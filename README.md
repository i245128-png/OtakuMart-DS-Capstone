# OtakuMart-DS-Capstone
Data Structures capstone: OtakuMart e-commerce system in C++
# OtakuMart – Anime Merchandise E-Commerce System

**CS2003: Data Structures & Business Applications – Capstone Project**

OtakuMart is a console-based E-Commerce Management System written in C++. It helps a small anime merchandise business manage its product catalogue, customer shopping carts, limited-edition preorders, and delivery planning, using core data structures and algorithms studied in the course.

---

## 1. Problem Statement

Small businesses that sell anime merchandise often struggle to manage their products, customer purchases, limited-edition releases, and delivery operations. Doing this by hand is slow and error-prone: product catalogues are hard to search and sort, carts are easy to get wrong, limited-stock releases cause unfair first-come confusion, and delivery costs are calculated manually.

OtakuMart solves this with one integrated application where each business problem is handled by the data structure or algorithm that suits it best.

---

## 2. Features

| # | Feature | Data Structure / Algorithm |
|---|---------|----------------------------|
| 1 | Browse products by category (Apparel, Figurine, Poster, Accessory), sorted by price or rating | Insertion Sort, Bubble Sort, Dynamic Array (`vector`) |
| 2 | Search a product by ID or by name | Binary Search |
| 3 | Shopping cart: add items, view cart, calculate total | Dynamic Array (`vector`) |
| 4 | Undo the most recent cart addition | Stack (LIFO) |
| 5 | Limited-edition preorders with VIP priority and first-come-first-served within each group | Min-Heap / Priority Queue |
| 6 | Release preorders while tracking remaining stock | Heap deletion (heapify down) |
| 7 | Delivery route planner between 6 Pakistani cities | Graph (Adjacency List), Dijkstra's Algorithm |
| 8 | Delivery charge calculation (rider charge + store fee) | Applied on the Dijkstra shortest distance |
| 9 | Sorting benchmark (comparison counts and timing) | Benchmarking Insertion vs Bubble Sort |
| 10 | Store overview (catalogue, preorder, and cart statistics) | Shared data from all modules |
| 11 | Input validation on all menus and quantities | – |

---

## 3. System Architecture Overview

The whole system is a single C++ program (`FINALPROJECT_DS.cpp`) with a main menu that connects four modules. All modules share one `Product` catalogue of 20 items.

```
                      ┌──────────────────────────┐
                      │        Main Menu         │
                      └────────────┬─────────────┘
     ┌─────────────┬───────────────┼───────────────┬──────────────┐
     ▼             ▼               ▼               ▼              ▼
┌──────────┐ ┌───────────┐ ┌────────────┐ ┌──────────────┐ ┌───────────┐
│ Product  │ │  Search   │ │  Cart &    │ │  Limited     │ │ Delivery  │
│ Browsing │ │  & Sort   │ │  Undo      │ │  Preorders   │ │ Planner   │
│          │ │ Benchmark │ │            │ │              │ │           │
│ Insertion│ │ Binary    │ │ Vector +   │ │ Min-Heap     │ │ Graph +   │
│ / Bubble │ │ Search    │ │ Stack      │ │ (Priority Q) │ │ Dijkstra  │
└──────────┘ └───────────┘ └────────────┘ └──────────────┘ └───────────┘
                      ┌──────────────────────────┐
                      │ Shared: Product catalogue│
                      │ printing & input helpers │
                      │ Store Overview           │
                      └──────────────────────────┘
```

**Main menu options**

```
1 View Products      5 Delivery Planner
2 Search Products    6 Store Overview
3 Customer Cart      7 Sorting Benchmark
4 Limited Preorders  0 Exit
```

### How the modules work

**Module 1 – Cart & Undo (Linear Structures)**
The cart is a `vector<CartItem>`. Every time an item is added, an `UndoAction` (product ID and quantity) is pushed onto a hand-written array-based `Stack` (capacity 100). "Undo Last Add" pops the newest action and reverses it, removing the item from the cart if its quantity drops to zero. Adding the same product twice increases its quantity instead of creating a duplicate line.

**Module 2 – Product Catalogue & Searching (Data Processing & Efficiency)**
Products are stored in a `vector<Product>`. Insertion Sort orders products by price, and Bubble Sort orders them by rating. Binary Search finds a product by ID (the catalogue is already in ID order) or by name (the list is first sorted A to Z). The Sorting Benchmark runs in two parts: it counts comparisons for the catalogue as-is, already sorted (best case), and reversed (worst case), and it also times both sorts with `std::chrono` on 3000 products.

**Module 3 – Limited-Edition Preorders (Hierarchical Structures)**
Each preorder gets one priority number, and the **smallest number is served first**:
- VIP customer: `priority = arrival number`
- Regular customer: `priority = arrival number + 1000`

This guarantees every VIP is served before every regular customer, while customers in the same group are served in arrival order. The priorities are stored in a **Min-Heap** built on a `vector<int>`. Insertion adds at the end and swaps upward. Release removes the root, moves the last element to the top, and heapifies down. Remaining stock is tracked, and customers are told when the drop is sold out.

**Module 4 – Delivery Route Planning (Graph Algorithms)**
Six cities (Karachi, Lahore, Islamabad, Peshawar, Quetta, Multan) are stored as a graph using an **adjacency list** built from arrays (`roadCount`, `roadTo`, `roadKm`). Roads are bidirectional. **Dijkstra's algorithm** finds the shortest distance from the start city, and a `cameFrom` array is walked backwards to print the route. Delivery cost is then calculated:
- Rider charge = `km × Rs 2`
- Store fee = `Rs 150 + km / 10`

---

## 4. Module Coverage and Design Justification

The project implements at least one topic from each of the four required modules.

| Required Module | Implemented | Where it is used |
|-----------------|-------------|------------------|
| **Linear Structures & Process Queues** | Dynamic Arrays (`vector`), Stack | Cart storage; undo history |
| **Hierarchical Structures** | Heap / Priority Queue (Min-Heap) | Limited-edition preorder release |
| **Network Analysis & Graph Algorithms** | Graph (Adjacency List), Dijkstra's Shortest Path | Delivery routes and charges |
| **Data Processing & Efficiency Benchmarking** | Binary Search, Insertion Sort, Bubble Sort, Benchmarking | Product browsing, searching, performance comparison |

### Why these were chosen

- **Stack for undo:** Undo always reverses the *most recent* action, which is exactly last-in, first-out.
- **Min-Heap for preorders:** The business needs the highest-priority customer served next. A heap gives that in O(log n) for both insert and release, without re-sorting the whole list after each new preorder.
- **Adjacency list + Dijkstra for delivery:** Roads between cities have different distances, so a plain BFS would not find the shortest route. The road network is sparse (7 roads), which makes an adjacency list the natural representation.
- **Binary Search for lookups:** The catalogue is kept in sorted order, so each search halves the remaining range, O(log n).
- **Insertion and Bubble Sort:** Both are simple to implement and explain, and benchmarking them against each other shows how input order affects performance (best case, worst case, and large input).

### Topics not implemented, and why

| Topic | Reason for exclusion |
|-------|----------------------|
| Linked Lists | A `vector` gives fast index access, which the cart and catalogue need. The cart is small, so the cost of inserting or removing in the middle is negligible. |
| Queues | The preorder system needs *priority* order (VIP first), not plain FIFO, so the Min-Heap priority queue replaces a normal queue. |
| BST / AVL / B-Tree | The catalogue is searched with Binary Search on a sorted array, and the catalogue is fixed in size, so a self-balancing tree adds complexity without benefit. |
| BFS / DFS | They find paths by number of edges, not distance. Delivery needs the shortest *kilometres*, so Dijkstra is the correct choice. |
| Bellman-Ford | All road distances are positive, so Dijkstra is sufficient and faster. |
| Prim's / Kruskal's MST | The business goal is shortest route between two cities, not connecting all cities at minimum total cost. |
| Linear Search | Binary Search is used for the sorted catalogue. Linear scanning appears only to merge cart items. |
| Recursion | The heap, binary search and Dijkstra were written iteratively with loops, which avoids stack overhead and is easier to trace. |

---

## 5. How to Compile and Run

**Requirements:** a C++ compiler such as g++ (C++11 or later).

```bash
g++ FINALPROJECT_DS.cpp -o otakumart
./otakumart
```

On Windows (Git Bash or Command Prompt):

```bash
g++ FINALPROJECT_DS.cpp -o otakumart.exe
otakumart.exe
```

---

## 6. Project Structure

```
OtakuMart-DS-Capstone/
├── FINALPROJECT_DS.cpp   # Complete source code (all four modules)
├── README.md             # Project documentation
└── .gitignore
```

---

## 7. Group Members and Contributions

| Member | Roll No. | Responsibility |
|--------|----------|----------------|
| **Mahnoor** | i245128 | Module 1: Cart & Undo Management (Stack, Dynamic Array). Repository setup and integration. |
| **Hamna Aman** | i244096 | Module 2: Product Catalogue, Searching & Sorting (Insertion Sort, Bubble Sort, Binary Search, Benchmarking) |
| **Fatima Jabeen** | i244081 | Module 3: Limited-Edition Preorders (Min-Heap, Priority Queue) |
| **Muhammad Nabeel Ahmed** | i245149 | Module 4: Delivery Route Planning (Graph, Adjacency List, Dijkstra, delivery charges) |

All members worked together on the main menu, input validation, store overview, testing, and documentation.

---

## 8. Complexity Summary

| Algorithm | Time Complexity |
|-----------|-----------------|
| Stack push / pop | O(1) |
| Insertion Sort | O(n²) worst case, O(n) best case |
| Bubble Sort (with early exit) | O(n²) worst case, O(n) best case |
| Binary Search | O(log n) |
| Heap insert / delete | O(log n) |
| Dijkstra (array-based) | O(V²), where V = 6 cities |
