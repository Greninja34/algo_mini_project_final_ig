# PPT Presentation — Slide-by-Slide Outline
# Jackfruit Assignment SET 1

> Each section below corresponds to one slide (or a small group of slides).
> Content is structured to match the four required PPT sections:
> 1. Algorithm Design  2. Complexity Analysis  3. Implementation Details  4. Experimental Evaluation

---

## TITLE SLIDE
- **Title**: Jackfruit Assignment — SET 1
- **Subtitle**: Algorithmic Problem-Solving, Brute-Force Sorting & Exhaustive Knapsack
- **Team**: [Your names here]
- **Date**: April 2026

---

# SECTION 1: ALGORITHM DESIGN
*"A comprehensive explanation of the approach, including key ideas and relevant pseudocode."*

---

## Slide 1.1 — Q1: Problem Classification Overview

| Problem | Type | Strategy |
|---|---|---|
| (a) Shortest road path | Graph — Shortest Path | Greedy (Dijkstra) |
| (b) Job scheduling | Combinatorial Optimisation | Greedy (EDF) |
| (c) Duplicate detection | Searching / Set Membership | Hashing |

**Key Idea**: Matching the right design strategy to the problem type is the foundation of efficient algorithm design.

---

## Slide 1.2 — Q1(a): Dijkstra's Algorithm

- **Problem**: Find shortest path in a weighted graph (road network)
- **Strategy**: Greedy — always expand the closest unvisited node
- **Why Greedy works**: Non-negative edge weights guarantee that once a node is finalised, its distance is optimal

**Pseudocode**:
```text
Dijkstra(Graph, source):
  dist[all] ← ∞;  dist[source] ← 0
  Q ← PriorityQueue(all vertices)
  WHILE Q not empty:
    u ← Extract-Min(Q)
    FOR each neighbor v of u:
      IF dist[u] + w(u,v) < dist[v]:
        dist[v] ← dist[u] + w(u,v)
```

---

## Slide 1.3 — Q1(b): Job Scheduling (EDF)

- **Problem**: Schedule n jobs on one machine to minimise maximum latency
- **Strategy**: Sort jobs by earliest deadline first
- **Correctness**: Exchange argument — swapping any inversion increases latency

**Pseudocode**:
```text
ScheduleJobs(Jobs):
  SORT Jobs by Deadline (ascending)
  current_time ← 0
  FOR each job j:
    current_time += j.ProcessingTime
    latency ← max(0, current_time − j.Deadline)
```

---

## Slide 1.4 — Q1(c): Duplicate Detection via Hashing

- **Problem**: Find duplicates in a large database
- **Strategy**: Hash Set — O(1) lookup per entry, O(n) total
- **Data Structure Role**: Hash Set transforms O(n²) brute-force → O(n)

**Pseudocode**:
```text
FindDuplicates(Entries):
  seen ← HashSet()
  FOR each entry e:
    IF e IN seen: report duplicate
    ELSE: insert e into seen
```

---

## Slide 1.5 — Q2: Selection Sort & Bubble Sort — Algorithm Design

**Selection Sort**:
- Scan unsorted portion for minimum, swap it to front
- Repeat for shrinking unsorted portion

**Bubble Sort**:
- Compare adjacent pairs, swap if out of order
- Largest element "bubbles up" each pass

Both are **brute-force**: no decomposition, no preprocessing — just direct, exhaustive scanning.

---

## Slide 1.6 — Q2: Hand-Traced Passes on A = [64, 25, 12, 22, 11]

**Selection Sort**:
```text
[64, 25, 12, 22, 11] → [11, 25, 12, 22, 64] → [11, 12, 25, 22, 64]
→ [11, 12, 22, 25, 64] → [11, 12, 22, 25, 64]
```

**Bubble Sort**:
```text
[64, 25, 12, 22, 11] → [25, 12, 22, 11, 64] → [12, 22, 11, 25, 64]
→ [12, 11, 22, 25, 64] → [11, 12, 22, 25, 64]
```

---

## Slide 1.7 — Q3: 0/1 Knapsack — Exhaustive Search via Bit-Masking

- **Problem**: Select items maximising value without exceeding capacity W
- **Approach**: Enumerate all 2ⁿ subsets using bit-masks
- **Bit-mask idea**: Integer `mask` from 0 to 2ⁿ−1; bit j = 1 means "include item j"

**Core logic**:
```text
FOR mask = 0 TO 2^n − 1:
  compute weight & value of items in mask
  IF weight ≤ W AND value > best: update best
```

---

## Slide 1.8 — Q3: Subset Enumeration Result

Items: (w=2,v=3), (w=3,v=4), (w=4,v=5), (w=5,v=6) | W = 8

| Mask | Binary | Items | Weight | Value | Feasible |
|---|---|---|---|---|---|
| 3 | 0011 | {1,2} | 5 | 7 | [Yes] |
| 5 | 0101 | {1,3} | 6 | 8 | [Yes] |
| 6 | 0110 | {2,3} | 7 | 9 | [Yes] |
| 9 | 1001 | {1,4} | 7 | 9 | [Yes] |
| **10** | **1010** | **{2,4}** | **8** | **10** | **[Yes] OPTIMAL** |

**Answer**: Items 2 & 4 → Weight = 8, Value = **10**

---

# SECTION 2: COMPLEXITY ANALYSIS
*"A justified evaluation of the algorithm's time complexity."*

---

## Slide 2.1 — Q1: Complexity Summary

| Algorithm | Time Complexity | Space |
|---|---|---|
| Dijkstra (binary heap) | O((V+E) log V) | O(V) |
| EDF Scheduling | O(n log n) | O(1) |
| Hash-based Duplicates | O(n) expected | O(n) |

---

## Slide 2.2 — Q2: Sorting Complexity — Derivation

**Both algorithms** use nested loops:
- Inner loop runs (n-1) + (n-2) + ... + 1 = **n(n-1)/2** times

| Metric | Selection Sort | Bubble Sort (naive) |
|---|---|---|
| Comparisons (all cases) | n(n-1)/2 = Θ(n²) | n(n-1)/2 = Θ(n²) |
| Swaps (best) | 0 | 0 |
| Swaps (worst) | n−1 | n(n-1)/2 |
| Space | O(1) | O(1) |

For n=5: Both perform exactly 10 comparisons. ✓

---

## Slide 2.3 — Q3: Knapsack Complexity — Formal Analysis

**Time**: O(n · 2ⁿ)
- 2ⁿ subsets × n items checked per subset

**Growth**:
| n | 2ⁿ | Approx. Time |
|---|---|---|
| 20 | ~1M | 0.27 sec |
| 25 | ~33M | 8.24 sec |
| 30 | ~1B | ~5 min |
| 40 | ~1T | ~5 days |

Each extra item **doubles** the computation time.

**Space**: O(1) auxiliary — only mask, weight, value, and best stored.

---

# SECTION 3: IMPLEMENTATION DETAILS
*"A description of the programming strategy, data structures employed, and design techniques used."*

---

## Slide 3.1 — Programming Environment

| Aspect | Choice |
|---|---|
| Language | C (ISO C99) |
| Compiler | GCC |
| Optimisation | -O0 for benchmarking (no compiler shortcuts) |
| Timing | `clock()` from `<time.h>` for CPU time measurement |
| Plotting | Python 3 + matplotlib |

---

## Slide 3.2 — Q2: Sorting Implementation Details

**Data Structure**: Plain integer array (in-place)
- No auxiliary arrays, linked lists, or heaps
- Only O(1) extra space: loop indices + one `temp` variable for swaps

**Design Technique**: Iterative brute-force
- Two nested `for` loops directly encode the algorithm pseudocode
- Counter variables track comparisons and swaps for verification

**Key Code Pattern**:
```c
// Selection Sort — find min in unsorted portion
for (int j = i + 1; j < n; j++) {
    comparisons++;
    if (arr[j] < arr[min_idx]) min_idx = j;
}
// Single swap per pass
if (min_idx != i) { swap(arr[i], arr[min_idx]); swaps++; }
```

---

## Slide 3.3 — Q3: Knapsack Implementation Details

**Data Structure**: Array of structs
```c
typedef struct { int weight, value; } Item;
```

**Design Technique**: Bit-masking for subset enumeration
- `1LL << n` computes 2ⁿ (using `long long` to support n up to 62)
- `mask & (1LL << j)` tests if item j is in the current subset
- No recursion, no memoisation table, no dynamic allocation

**Advantages over recursive enumeration**:
- No stack overflow risk
- No function-call overhead
- Cache-friendly sequential memory access

---

# SECTION 4: EXPERIMENTAL EVALUATION
*"An outline of the input datasets, test cases considered, and an analysis of the obtained results."*

---

## Slide 4.1 — Q2: Sorting Verification

| Input | Algorithm | Comparisons | Swaps | Output |
|---|---|---|---|---|
| [64,25,12,22,11] | Selection Sort | 10 | 3 | [11,12,22,25,64] ✓ |
| [64,25,12,22,11] | Bubble Sort | 10 | 9 | [11,12,22,25,64] ✓ |

Programmatic results **match** the hand-traced values exactly.

---

## Slide 4.2 — Q3: Knapsack Test Case Verification

- **Input**: Items {(2,3), (3,4), (4,5), (5,6)}, W = 8
- **All 16 subsets** enumerated (2⁴ = 16)
- **9 feasible** subsets (weight ≤ 8)
- **Optimal**: Mask 1010 → Items {2, 4} → Weight=8, Value=**10** ✓

---

## Slide 4.3 — Q3: Benchmark Results & Exponential Growth

**Benchmark Setup**:
- 25 pseudo-random items (seed=42), W = half total weight
- Compiled with `gcc -O0`

| n | Time (sec) | Ratio to previous |
|---|---|---|
| 5 | 0.000006 | — |
| 10 | 0.000191 | 31.8× |
| 15 | 0.006296 | 33.0× |
| 20 | 0.267110 | 42.4× |
| 25 | 8.241428 | 30.9× |

**Ratios ≈ 32 = 2⁵**, confirming the theoretical O(2ⁿ) growth.

*(Include knapsack_plot.png graph here)*

---

## Slide 4.4 — Q3: Exhaustive Search vs Dynamic Programming

| | Exhaustive | DP |
|---|---|---|
| Time | O(n · 2ⁿ) | O(n · W) |
| Space | O(1) | O(n · W) |
| n = 25 | ~8 sec | < 1 ms |
| n = 40 | ~5 days | < 1 ms |

**Conclusion**: DP is vastly superior for practical problem sizes, but exhaustive search has O(1) space advantage and serves as a correctness baseline.

---

## CLOSING SLIDE

**Summary**:
- Q1: Classified 3 real-world problems; matched Greedy and Hashing strategies
- Q2: Traced, analysed, and implemented Selection & Bubble Sort — both Θ(n²) brute-force
- Q3: Implemented exhaustive 0/1 Knapsack with bit-masking; confirmed O(n·2ⁿ) experimentally

**Key Takeaway**: Algorithm design strategy must match the problem structure. Brute-force (Q2, Q3) guarantees correctness but does not scale. Greedy (Q1) and DP (Q3 alternative) exploit problem structure for polynomial-time solutions.

---
