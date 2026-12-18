# Memory Allocation Simulator

> A C++ console application that simulates how an operating system assigns memory to processes using the **First Fit**, **Best Fit**, and **Worst Fit** allocation strategies.

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey)
![License](https://img.shields.io/badge/license-MIT-green)
![Status](https://img.shields.io/badge/status-complete-success)

---

## Table of Contents

- [Overview](#overview)
- [The Three Strategies](#the-three-strategies)
- [Worked Example](#worked-example)
- [Features](#features)
- [Sample Output](#sample-output)
- [Getting Started](#getting-started)
- [Usage](#usage)
- [How It Works](#how-it-works)
- [Project Structure](#project-structure)
- [Learning Outcomes](#learning-outcomes)
- [Limitations and Future Work](#limitations-and-future-work)
- [Author](#author)
- [License](#license)

---

## Overview

When several processes ask for memory at the same time, the operating system has to decide **which free block of memory goes to which process**. That decision is called a *memory placement strategy*, and the choice has a direct effect on how much memory is wasted and how many processes fit.

This simulator makes that decision visible. You enter the available memory blocks and the processes waiting for memory, and the program runs **all three classic strategies on the same input**, then shows you side by side:

- which block each process received,
- which processes could not be placed at all,
- how much memory was left unused inside each block (internal fragmentation),
- how much free memory remained at the end.

Because every strategy sees the exact same input, the comparison is fair — and the differences between them become obvious immediately.

**Course context:** built as an academic project for the Operating Systems course.

---

## The Three Strategies

| Strategy | Rule | Strength | Weakness |
|---|---|---|---|
| **First Fit** | Scan from the beginning, take the **first** block that is big enough | Fastest — stops searching as soon as it finds a fit | Tends to clutter the start of memory with small leftovers |
| **Best Fit** | Check every block, take the **smallest** one that still fits | Wastes the least space per allocation; usually places the most processes | Slowest — must examine every block; leaves many tiny unusable fragments |
| **Worst Fit** | Check every block, take the **largest** one available | The leftover piece stays large, so it may still be useful later | Destroys big blocks early, so large processes later get nothing |

---

## Worked Example

This is the classic textbook case, and the simulator reproduces it exactly.

**Memory blocks:** `100, 500, 200, 300, 600`
**Processes:** `212, 417, 112, 426`

| Process | First Fit | Best Fit | Worst Fit |
|---|---|---|---|
| P1 (212) | Block 2 (500) | Block 4 (300) | Block 5 (600) |
| P2 (417) | Block 5 (600) | Block 2 (500) | Block 2 (500) |
| P3 (112) | Block 2 (leftover 288) | Block 3 (200) | Block 5 (leftover 388) |
| P4 (426) | ❌ **Not allocated** | Block 5 (600) | ❌ **Not allocated** |
| **Placed** | **3 / 4** | **4 / 4** ✅ | **3 / 4** |

**What this teaches:** all three strategies had the same 1700 units of memory and the same 1167 units of demand, yet only **Best Fit** placed every process. First Fit and Worst Fit broke up the large blocks too early, so the 426-unit process had nowhere left to go — even though plenty of memory was still free. This is **external fragmentation**: free memory exists, but not in one usable piece.

---

## Features

- ✅ Implements all three strategies — **First Fit**, **Best Fit**, **Worst Fit**
- ✅ Runs every strategy on the **same input** for a fair comparison
- ✅ Takes memory block sizes and process sizes **interactively from the user**
- ✅ Displays memory state **before and after** each allocation
- ✅ Clearly reports **processes that could not be allocated**
- ✅ Reports **remaining free memory** and per-block leftovers
- ✅ **Input validation** — rejects non-numeric input, zero and negative sizes
- ✅ Clean tabular console output, no external libraries required

---

## Sample Output

> Example run — your values will differ.

```
=========================================
      MEMORY ALLOCATION SIMULATOR
=========================================

Enter number of memory blocks: 5
Enter size of block 1: 100
Enter size of block 2: 500
Enter size of block 3: 200
Enter size of block 4: 300
Enter size of block 5: 600

Enter number of processes: 4
Enter size of process 1: 212
Enter size of process 2: 417
Enter size of process 3: 112
Enter size of process 4: 426

--------- FIRST FIT ---------
Process   Size    Block     Block Size   Remaining
P1        212     2         500          288
P2        417     5         600          183
P3        112     2         288          176
P4        426     --        Not Allocated

Processes allocated : 3 / 4
Total free memory   : 759
-----------------------------

--------- BEST FIT ----------
Process   Size    Block     Block Size   Remaining
P1        212     4         300          88
P2        417     2         500          83
P3        112     3         200          88
P4        426     5         600          174
Processes allocated : 4 / 4
Total free memory   : 533
-----------------------------

--------- WORST FIT ---------
Process   Size    Block     Block Size   Remaining
P1        212     5         600          388
P2        417     2         500          83
P3        112     5         388          276
P4        426     --        Not Allocated

Processes allocated : 3 / 4
Total free memory   : 759
-----------------------------

SUMMARY
Best Fit placed the most processes (4 / 4).
```

---

## Getting Started

### Prerequisites

A C++ compiler supporting C++11 or later:

| Platform | Compiler | Install |
|---|---|---|
| Windows | MinGW-w64 (g++) | [winlibs.com](https://winlibs.com) or MSYS2 |
| Linux | g++ | `sudo apt install g++` |
| macOS | clang++ | `xcode-select --install` |

### Installation

```bash
git clone https://github.com/<your-username>/memory-allocation-simulator.git
cd memory-allocation-simulator
```

### Build

```bash
g++ -std=c++17 -Wall -Wextra -o simulator main.cpp
```

### Run

**Linux / macOS**
```bash
./simulator
```

**Windows**
```bash
simulator.exe
```

---

## Usage

The program runs as a guided prompt:

1. Enter the **number of memory blocks**, then the size of each block.
2. Enter the **number of processes**, then the size of each process.
3. The simulator runs **First Fit, Best Fit and Worst Fit** on that input and prints a report for each.
4. A final summary compares the three.

**Tip:** to reproduce the textbook example above, enter blocks `100 500 200 300 600` and processes `212 417 112 426`.

All input is validated — letters, symbols, zero and negative numbers are rejected with a clear message and the prompt is repeated, so the program never crashes on bad input.

---

## How It Works

1. **Input stage** — block sizes and process sizes are read into `std::vector<int>` containers. Each entry passes through a validation helper built on `std::stringstream`, which confirms the text really is a positive integer before accepting it.

2. **Fresh copy per strategy** — before each strategy runs, the original block list is copied. This is the key to a fair comparison: every strategy starts from identical memory, so no strategy is affected by what another one did.

3. **Allocation loop** — for each process in order, the strategy picks a block:
   - *First Fit* — returns the index of the first block where `blockSize >= processSize`.
   - *Best Fit* — scans all blocks and keeps the index with the **smallest** sufficient size.
   - *Worst Fit* — scans all blocks and keeps the index with the **largest** sufficient size.

   If a block is found, the process size is subtracted from it and the pairing is recorded. If no block fits, the process is marked **Not Allocated**.

4. **Reporting** — after each strategy the program prints the allocation table, the unallocated processes, the leftover space in every block, and the total remaining free memory.

5. **Comparison** — the three results are summarised so the effect of the placement rule is visible at a glance.

---

## Project Structure

```
memory-allocation-simulator/
├── main.cpp      # all source code: input, validation, the three strategies, reporting
└── README.md     # this file
```

---

## Learning Outcomes

- Understand how an operating system performs **contiguous memory allocation**.
- Compare **First Fit, Best Fit and Worst Fit** on identical input and explain why their results differ.
- Recognise **internal fragmentation** (space wasted inside an allocated block) and **external fragmentation** (free memory split into pieces too small to use).
- Appreciate the trade-off between **search speed** and **space efficiency** — First Fit is fastest, Best Fit usually packs tightest.
- Practise C++ with **STL vectors**, functions, loops and `stringstream`-based input validation.

---

## Limitations and Future Work

This is a teaching simulator, so some real-world behaviour is deliberately left out:

- Memory is **not released** — processes never terminate, so block reuse is not modelled.
- No **compaction** (defragmentation) step.
- No **paging** or **segmentation**; this covers contiguous allocation only.
- Allocation order is fixed to the input order; no scheduling or priorities.

Possible extensions:

- [ ] Add process termination so memory can be freed and reused
- [ ] Add a **Next Fit** strategy
- [ ] Add a compaction routine and show fragmentation before and after
- [ ] Report fragmentation as a percentage
- [ ] Read input from a file for repeatable test cases
- [ ] Add unit tests for each allocation function

---

## Author

**Wasi Ullah Asif**
Software Engineering Student

Developed as an academic project to understand memory allocation techniques in Operating Systems.

---

## License

Released under the MIT License. See [`LICENSE`](LICENSE) for details.
