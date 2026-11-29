# RouteWise - Smart Delivery and Route Optimization System

A console-based C++ application for a courier company. It manages customers and parcels, schedules normal and urgent deliveries, keeps delivery history with undo, indexes parcels in search trees, and works on a city road network to find reachable locations, shortest routes and a minimum-cost network.

**Course:** CL2001 - Data Structures Lab
**Team members:** Mehlaqaa Tanveer(25F-0791) Eman Fatima(25F-0603) Maryam (25F-0501)

All data structures are implemented by us. No STL containers (vector, list, stack, queue, map, etc.) are used.

---

## Problem Description

A growing courier company receives parcels all day. Some are normal and some are urgent. The old manual workflow made it hard to prioritize urgent parcels, find parcel records quickly, check whether a destination can be reached, and choose good routes. RouteWise brings all of this into one program.

---

## Features

| Module | Feature |
|---|---|
| 1 | Register customers and parcels (dynamic memory), fast parcel lookup by tracking ID |
| 2 | Normal delivery requests in arrival order, urgent requests by priority |
| 3 | Delivery history and undo of the last status-changing operation |
| 4 | BST and AVL parcel index with a height comparison |
| 5 | City delivery network (adjacency list and adjacency matrix), add locations and roads |
| 6 | BFS and DFS traversal, reachability check |
| 7 | Shortest delivery route (Dijkstra) |
| 8 | Minimum spanning tree of the network (Prim) |

---

## Data Structures Used

| Data Structure | Where it is used | Why |
|---|---|---|
| Singly linked list | Customer records, parcel records, delivery history | Dynamic size, easy insertion |
| Hash table (linear probing) | Parcel lookup by tracking ID | Very fast search |
| Queue (linked list) | Normal delivery requests | First come, first served |
| Max heap (array) | Urgent delivery requests | Highest priority comes out first. Equal priority is decided by arrival order |
| Stack (linked list) | Undo of the last operation | Last operation done is the first one undone |
| BST | Ordered parcel index by tracking ID | Insert, search, sorted traversal |
| AVL tree | Balanced parcel index | Keeps height small, so searching stays fast |
| Graph (adjacency list + adjacency matrix) | City road network | Locations are vertices, roads are weighted edges |
| Queue (int) | BFS and reachability check | Visits locations level by level |
| Stack (int) | DFS | Goes deep before backtracking |

### Algorithms

- **BFS / DFS:** traversal order and reachability of a destination.
- **Dijkstra:** shortest route and total distance between two locations.
- **Prim:** minimum spanning tree and total minimum network cost.
- **AVL rotations:** left, right, left-right and right-left rotations keep the tree balanced.

---

## How the System Works (Workflow)

1. Add the locations and roads of the city (options 14 and 15).
2. Register the customer (option 1), then register the parcel (option 2). The parcel is stored in the parcel list and indexed in the hash table, BST and AVL tree.
3. Track the parcel with its tracking ID (option 3).
4. Choose normal delivery (option 4) or urgent delivery (option 5).
5. Process the next delivery (option 6). Urgent parcels are always served before normal ones.
6. Find the best route for the driver (option 18).
7. Mark the parcel as delivered (option 7).
8. If a mistake was made, undo the last operation (option 8).

Parcel status changes: Registered -> Pending -> In Transit -> Delivered.

---

## Build and Run

Requirements: a C++ compiler such as g++ (C++98 or later).

```
g++ RouteWise.cpp -o RouteWise
./RouteWise
```

On Windows (Command Prompt), run `RouteWise.exe` instead of `./RouteWise`.

### Running the demo with the sample data

`sample_input.txt` contains all the keystrokes for a full demonstration. It registers 3 customers, 8 parcels, 8 locations and 12 roads, then runs dispatching, undo, traversals, shortest path, MST and the tree comparison.

```
./RouteWise < sample_input.txt
```

You can also run the program normally and enter your own customers, parcels, locations and roads. Nothing is hard-coded.

---

## Menu

```
 1. Register Customer
 2. Register Parcel
 3. Search Parcel
 4. Add Normal Delivery Request
 5. Add Urgent Delivery Request
 6. Process Next Delivery
 7. Mark Parcel as Delivered
 8. Undo Last Operation
 9. Display Pending Deliveries
10. Display Parcel Records
11. Display Customers
12. Display Delivery History
13. Display City Network
14. Add Delivery Location
15. Add Road
16. BFS Network Traversal
17. DFS Network Traversal
18. Find Shortest Delivery Route
19. Generate Minimum Delivery Network
20. Compare BST and AVL Performance
21. Display System Statistics
 0. Exit
```

---

## Sample Network

Locations: Warehouse, City Center, University, Hospital, Airport, Railway Station, Industrial Area, Residential Area.

Example output for the sample data:

```
Recommended route: Warehouse -> City Center -> Hospital -> Airport
Total distance/cost: 18

Selected connections (MST):
  Warehouse - Industrial Area : 4
  Warehouse - City Center : 5
  City Center - Hospital : 3
  City Center - Railway Station : 4
  Hospital - Residential Area : 5
  City Center - University : 6
  University - Airport : 7
Total minimum network cost: 34

BST height: 8
AVL height: 4   (for 8 parcels with sequential tracking IDs)
```

The BST height is large because the tracking IDs are inserted in sorted order, which makes the BST a chain. The AVL tree rotates to stay balanced.

---

## Time Complexity

n = number of items, h = tree height, V = vertices (locations), E = edges (roads).

| Operation | Time Complexity |
|---|---|
| Hash table insert / search | O(1) average, O(n) worst case |
| Queue enqueue / dequeue | O(1) |
| Heap insert / remove top | O(log n) |
| Heap remove a specific parcel (undo) | O(n) |
| Stack push / pop | O(1) |
| Linked list insert at head | O(1) |
| Linked list search | O(n) |
| BST insert / search | O(h), worst case O(n) |
| AVL insert / search | O(log n) |
| BFS / DFS (adjacency list) | O(V + E) |
| Dijkstra (our array version) | O(V^2) |
| Prim (our array version) | O(V^2) |

---

## Memory Management

Customers, parcels, queue nodes, tree nodes, graph edges and the heap array are allocated dynamically with `new`. Every class has a destructor that releases its memory. All parcel objects are owned by the parcel list in `ParcelManager`. The hash table, BST, AVL tree, queue, heap and undo stack only store pointers to them, so each parcel is deleted exactly once.

---

## Limitations

- Data is not saved between runs (file storage was an optional enhancement).
- A parcel's source and destination are text. The dispatcher chooses the locations when asking for a route (option 18).
- The network supports up to 50 locations. The hash table holds about 1000 parcels.
- Roads are two-way and must have a positive distance.

---

## Screenshots
![alt text](<Screenshot 2026-11-29 071657.png>) ![alt text](<Screenshot 2026-11-29 071631.png>) ![alt text](<Screenshot 2026-11-29 071559.png>) ![alt text](<Screenshot 2026-11-29 071549.png>) ![alt text](<Screenshot 2026-11-29 071540.png>)

## Repository Structure

```
RouteWise/
|-- RouteWise.cpp
|-- sample_input.txt
|-- README.md
|-- screenshots/
```
