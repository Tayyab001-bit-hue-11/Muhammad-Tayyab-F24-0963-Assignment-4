# Muhammad-Tayyab-F24-0963-Assignment-4
# DSA Assignment 4 — University/City Information and Navigation System (Haripur)

**University of Haripur | Department of Information Technology**
**Course:** Data Structures and Algorithms (Post-Midterm) — Assignment 4 (10 Marks)

| Field | Value |
| :--- | :--- |
| **Student Name** | Muhammad Tayyab |
| **Roll Number** | F24-0963 (`BSDS - A`) |
| **Personalized Parameters** | `RR = 63`, `T = 6`, `U = 3` |
| **Hash Table Size (`m`)** | `11 + (63 mod 5) = 14` |
| **Hash Function** | `h(key) = (ASCII_sum(key) + 63) mod 14` |
| **BST Keys (`i = 0..9`)** | `63, 76, 89, 2, 15, 28, 41, 54, 67, 80` |
| **Graph Start / Destination** | `Start = 0` (University of Haripur) / `Dest = 3` (Haripur Railway Station) |
| **Programming Language** | C++ (Allowed headers only: `<iostream>`, `<string>`, `<ctime>`) |

## Implemented Data Structures & Operations
1. **Part 1 — Hash Tables (`m = 14`):** Separate chaining & linear probing, collision logging, search (existing & missing), deletion, and load factor.
2. **Part 2 — Binary Search Tree (BST):** Insertion (`i = 0..9`), rotated structure display, Inorder/Preorder/Postorder traversals, height (`5`), min (`2`), max (`89`), search `key_5` (`28`), and root deletion (`63` → successor `67`).
3. **Part 3 — City Graph, BFS & DFS:** 7 Haripur locations, 12 undirected Driving-mode edges, alphabetical adjacency list, custom-queue BFS, recursive DFS.
4. **Part 4 — Dijkstra's Shortest Path & Custom Binary Min-Heap:** Lazy-insertion min-heap, first 5 heap states, shortest path `0 -> 5 -> 3` (`8.4 km`).
5. **Part 5 — Topological Sort (Kahn's Algorithm) & Cycle Detection:** 6 CS/SE courses, 7 prerequisites (`6/6`), plus reverse edge `C2 -> C1` cycle test (`1/6`).

## Compile & Run
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic Source_Code/Assignment4.cpp -o Assignment4
./Assignment4
