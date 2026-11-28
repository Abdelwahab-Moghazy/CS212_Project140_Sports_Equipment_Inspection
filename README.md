# CS212 – Project 140: Sports Equipment Inspection System

A menu-driven C++ console program, written in the same style as the CS212 labs.
Everything is in **one file**: `Source_Code/main.cpp`. No STL containers are used (no `std::stack`, `std::queue`, `std::list`, `std::map`).

| Structure | Role (from the project list) | Lab it follows |
|---|---|---|
| **Linked List** | Equipment condition records (ID, name, condition) | Lab 5 (`struct node`, `head`, `insertatend`, `deletenode`, `searchlist`, `printList`, `sortLinkedList`) |
| **BST** | Equipment lookup by ID (each node also points to the record in the list) | Lab 6 (`struct Node`, `insert`, `search`, `delNode`, `getSuccessor`, traversals) |
| **Queue** (array, size 5) | Equipment awaiting inspection – FIFO | Lab 3 Example 1 (`queueArr`, `front`, `rear`, `enqueue`, `dequeue`, `peek`, `isEmpty`, `isFull`, `size`, `display`) |
| **Stack** (array, size 100) | Recent inspection results – LIFO, used for undo | Lab 2 (`top = -1`, `n = 100`, `push`, `pop`, `isEmpty`, `isFull`, `size`, `display`) |
| **Sort** | Sort equipment by name | Lab 5 sort (`current` / `index` swap) |

## Folder layout
```
CS212_Project140_Sports_Equipment_Inspection/
  README.md          <- this file
  Source_Code/       <- main.cpp
  Report/            <- project report (.docx and .pdf)
  Screenshots/       <- put your labeled screenshots here
  Tests/             <- test cases
  Study_Guide.md     <- for the team: how to explain everything in the discussion
```

## How to compile and run (Visual Studio)
1. File → New → Project → **Empty Project (C++)**.
2. Right-click **Source Files** → Add → Existing Item → choose `main.cpp`.
3. Press **Ctrl + F5**.

(Command line: `g++ main.cpp -o inspection` then run `inspection`.)

## 2-minute demo
1. `17` load sample data → `6` display all.
2. `7` send **30**, `7` send **70** → `9` queue shows `30 70` (FIFO).
3. `8` inspect → `2` Needs Repair (30 comes out first). `8` again → `3` Damaged (70).
4. `12` history: 70 on top (LIFO). `10` peek. `15` needs attention.
5. `11` undo → 70 back to "Not Inspected" and back in the queue.
6. `13` BST traversals, `14` sort by name, `16` sizes, `18` exit.
