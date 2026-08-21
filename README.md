# Persistent Priority Queue (C++)

## Overview

This project implements a **persistent priority queue** using a **Binary Min Heap** with **file-based persistence**. The queue automatically saves its state to `data/priority_queue.db` after every modifying operation and reloads the saved data when the program starts.

## Supported Operations

* Insert
* Extract Minimum
* Extract Maximum
* Peek
* Update Priority
* Delete
* Check if Empty

## Data Structure

* **Binary Min Heap** implemented using `vector<Entry>`.
* Each entry contains:

  * `id` (unique identifier)
  * `priority`
  * `value`

## Project Structure

```text id="u1j4jm"
persistent-priority-queue/
│
├── module.cpp
├── README.md
└── data/
```

The file `priority_queue.db` is created automatically inside the `data` folder when the queue is first saved.

## How to Compile
```
g++ -std=c++11 module.cpp -o module
```

## How to Run

**Windows**

```
module.exe or ./module
```


## Time Complexity

| Operation   | Complexity |
| ----------- | ---------- |
| Insert      | O(log n)   |
| Extract Min | O(log n)   |
| Extract Max | O(n)       |
| Peek        | O(1)       |
| Update      | O(n)       |
| Delete      | O(n)       |
| Is Empty    | O(1)       |

## Real-World Use Cases

* Operating system process scheduling
* Job/task scheduling
* Emergency patient triage
* Network packet prioritization
* Event-driven systems
* Dijkstra's shortest path algorithm
