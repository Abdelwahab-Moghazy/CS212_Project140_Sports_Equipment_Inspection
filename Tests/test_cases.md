# Test Cases – Project 140

Start each group from a **fresh run** of the program. Take a screenshot of each test and save it in
`Screenshots/` (e.g. `T07_duplicate_id.png`). The expected outputs below were checked by running the program.

Names are one word (e.g. `TennisRacket`).

Menu: 1 Add · 2 Delete · 3 Update · 4 Find ID · 5 Find name · 6 Display · 7 Enqueue · 8 Inspect · 9 Queue ·
10 Peek · 11 Undo · 12 History · 13 Traversals · 14 Sort · 15 Attention · 16 Sizes · 17 Sample · 18 Exit

## A. Empty structures (before adding anything)
| # | Input | Expected output | Result |
|---|---|---|---|
| T01 | `6` | No equipment records. | |
| T02 | `8` | No equipment waiting for inspection. | |
| T03 | `11` | Stack Underflow! Nothing to undo. | |
| T04 | `10` | Stack is empty. No inspections yet. | |
| T05 | `13` | Tree is empty. | |
| T06 | `9` | Queue is Empty | |

## B. Normal operation
| # | Input | Expected output | Result |
|---|---|---|---|
| T07 | `1` → `10` → `Football` | Equipment 10 (Football) added. | |
| T08 | `4` → `10` | ID: 10 \| Name: Football \| Condition: Not Inspected | |
| T09 | `3` → `10` → `MatchFootball` | Equipment 10 updated (ID stays the same). | |
| T10 | `5` → `MatchFootball` | The record is printed (linear search) | |
| T11 | `7` → `10`, then `8` → `1` | Equipment 10 is now: Good | |
| T12 | `2` → `10`, then `4` → `10` | Equipment 10 deleted. / Equipment 10 not found. | |

## C. Boundary / single item
| # | Input | Expected output | Result |
|---|---|---|---|
| T13 | `1` → `5` → `Cone`, then `13` | Root only: Inorder 5, Preorder 5, Postorder 5 | |
| T14 | `2` → `5`, then `13` | Tree is empty. | |
| T15 | `17`, `2` → `20`, `2` → `80`, `13` | Leaves deleted. Inorder 30 40 50 60 70 | |
| T16 | then `2` → `50`, `13` | Root with 2 children deleted. Inorder 30 40 60 70, Preorder 60 30 40 70 | |
| T17 | `17`, `7` five times (50,30,70,20,40), `7` → `60` | Queue is Full (Overflow) | |
| T18 | then `8` five times, `7` → `60` | Queue empty → reset → 60 accepted | |

## D. Invalid input
| # | Input | Expected output | Result |
|---|---|---|---|
| T19 | Menu `abc` | Invalid input! Enter a number: | |
| T20 | Menu `99` | Invalid Choice! Please try again. | |
| T21 | `17`, `1` → `50` → `X` | Duplicate ID! Equipment 50 already exists. | |
| T22 | `1` → `-3` → `Y` | ID must be a positive number. | |
| T23 | `4` → `999` | Equipment 999 not found. | |
| T24 | `7` → `30` twice | Equipment 30 is already in the queue. | |
| T25 | `2` → `30` (while 30 is in the queue) | Cannot delete: equipment 30 is waiting for inspection. | |
| T26 | `8`, result `7`, then `x`, then `2` | Asks again each time, then: now Needs Repair | |

## E. Integration (one record through all structures)
| # | Input | Expected output | Result |
|---|---|---|---|
| T27 | `17`, `7`→`30`, `7`→`70`, `9` | Queue elements (front -> rear): 30 70 | |
| T28 | `8`→`2`, `8`→`3` | 30 inspected first (FIFO), then 70 | |
| T29 | `12` | 70 on top, then 30 (LIFO) | |
| T30 | `15` | 30 under Needs Repair, 70 under Damaged | |
| T31 | `11`, `9` | Undo: Equipment 70 is back to: Not Inspected; queue shows 70 | |
| T32 | `16` | List 7, Queue 1 / 5 next 70, Stack 1, BST not empty | |

## F. Algorithm
| # | Input | Expected output | Result |
|---|---|---|---|
| T33 | `17`, `13` | Inorder 20 30 40 50 60 70 80 · Preorder 50 30 20 40 70 60 80 · Postorder 20 40 30 60 80 70 50 | |
| T34 | `17`, `14` | Basketball, Dumbbell, Football, RowingMachine, TennisRacket, Treadmill, VolleyballNet | |
| T35 | after T34, `4` → `30` | Still finds Football (BST pointers updated after sort) | |
