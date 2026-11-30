# Make-Money-TP
Hi Professor, this tihs the repo for the make money TP 

```markdown
# Make Change Problem — Practical Work (UE 7: Mobility in Smart Cities)

**Team:** AYETOLOU Cynthia & ABIONA Boluwatife  
**Date:** November 2026  

## Overview

This repository contains the C++ implementation for the **Change-Making Problem** ($M = 12.35\text{ EUR}$ using coin denominations $L = \{5.00, 2.00, 1.00, 0.50, 0.20, 0.10, 0.05\}\text{ EUR}$). To avoid floating-point rounding inaccuracies, all values are processed as integer cents ($1235\text{ cents}$).

The project compares three algorithmic approaches:
1. **Greedy Algorithm (Part A):** Selects the largest fitting coin at each step. Evaluates ordered vs. unordered lists and verifies $O(N)$ linear time complexity.
2. **Full Recursive Enumeration (Part B):** Explores all valid combinations using backtracking, demonstrating exponential combinatorial growth ($266,724$ valid solutions for $12.35\text{ EUR}$).
3. **Branch-and-Bound / Cut & Price (Part C):** Minimizes the total number of coins by pruning branches that reach or exceed the best solution found so far (`current_coins >= best_nb_coins`).
4. **Counterexample Validation:** Demonstrates greedy failure on $L = \{5.00, 2.00, 1.50\}\text{ EUR}$ with $M = 9.50\text{ EUR}$, where the recursive cut method finds the optimal 4-coin solution ($1\times 5.00 + 3\times 1.50$).

## Repository Structure

```text
├── main.cpp      # Complete C++ source code (Greedy, Recursive All, Recursive with Cut, Benchmarks)
└── README.md     # Project documentation and build instructions

```

## How to Compile and Run

### Requirements

* A C++ compiler supporting C++17 or newer (`g++`, `clang++`, or MSVC).

### Linux / macOS

```bash
g++ -O2 -std=c++17 main.cpp -o make_change
./make_change

```

### Windows (MinGW / PowerShell)

```powershell
g++ -O2 -std=c++17 main.cpp -o make_change.exe
.\make_change.exe

```

## Summary of Experimental Results

| Method | Coin List / Target | Result | Execution Time |
| --- | --- | --- | --- |
| **Greedy (Ordered)** | Standard ($12.35\text{ EUR}$) | **6 coins** (Optimal) | $\sim 120\ \mu\text{s}$ |
| **Greedy (Unordered)** | Unsorted ($12.35\text{ EUR}$) | **124 coins** (Suboptimal) | $< 1\ \mu\text{s}$ |
| **Recursive (All Solutions)** | Standard ($12.35\text{ EUR}$) | **266,724 combinations** | $\sim 751.8\text{ ms}$ |
| **Recursive with Cut** | Standard ($12.35\text{ EUR}$) | **6 coins** (Optimal) | $< 0.5\text{ ms}$ |
| **Counterexample ($M = 9.50\text{ EUR}$)** | $\{5, 2, 1.5\}$ | Greedy: **Fails** / Cut: **4 coins** | $< 0.1\text{ ms}$ |

```

```
