# Jackfruit Assignment — SET 1

---

## Q1. Algorithmic Problem-Solving Fundamentals

### Problem Classification & Strategy Selection

| Sub-Problem | Problem Type | Design Strategy | Core Algorithm |
|---|---|---|---|
| (a) Shortest path in a road network | Graph — Shortest Path | Greedy | Dijkstra's Algorithm |
| (b) Job scheduling to minimise latency | Combinatorial Optimisation | Greedy | Earliest Deadline First (EDF) |
| (c) Detecting duplicates in a large DB | Searching / Set Membership | Space–Time Tradeoff | Hash Set lookup |

---

### 1. Classification Using Standard Taxonomy

**(a) Shortest Path in a Road Network**
- **Type**: Graph problem (specifically, single-source shortest path).
- A road network is naturally modelled as a weighted directed/undirected graph where intersections are vertices and roads are edges with non-negative weights (distance or travel time).

**(b) Scheduling Jobs on a Single Machine to Minimise Latency**
- **Type**: Combinatorial optimisation (sequencing / scheduling).
- We seek an optimal permutation of n jobs on one processor such that the maximum latency (finish time − deadline) is minimised.

**(c) Detecting Duplicate Entries in a Large Database**
- **Type**: Searching / set membership problem.
- Determining whether any record appears more than once is fundamentally a membership test over a stream of entries.

---

### 2. Algorithm Design Strategy for Each Problem

**(a) Greedy Strategy — Dijkstra's Algorithm**
- **Why it fits**: At every step, Dijkstra greedily selects the unvisited vertex with the smallest tentative distance. Because all edge weights are non-negative (physical distances), this local greedy choice is globally optimal — once a vertex is finalised, its shortest distance is guaranteed. No backtracking is needed.
- **Time Complexity**: O((V + E) log V) with a binary-heap priority queue.

**(b) Greedy Strategy — Earliest Deadline First (EDF)**
- **Why it fits**: Sorting jobs by deadline and processing them in that order minimises the maximum latency. The exchange argument proves optimality: swapping any two adjacent jobs that are out of deadline order can only increase (never decrease) the maximum latency.
- **Time Complexity**: O(n log n) dominated by sorting.

**(c) Space–Time Tradeoff — Hashing**
- **Why it fits**: By investing O(n) extra space in a hash set, we reduce the brute-force O(n²) all-pairs comparison to a single O(n) scan. Each entry is looked up in expected O(1) time and inserted if not already present.
- **Time Complexity**: O(n) expected, O(n²) worst-case (hash collisions).

---

### 3. Algorithm Design & Analysis Process Applied to Problem (b)

The general algorithm design process, applied step-by-step:

| Step | Application to Job Scheduling |
|---|---|
| **1. Understand the Problem** | Given n jobs with processing times p_i and deadlines d_i, schedule them on a single machine to minimise the maximum latency L_max = max(f_i − d_i), where f_i is the finish time of job i. |
| **2. Identify Problem Type** | Combinatorial optimisation — we need the best permutation out of n! possibilities. |
| **3. Choose Design Strategy** | Greedy (Earliest Deadline First), avoiding the exponential cost of exhaustive search over all n! permutations. |
| **4. Design the Algorithm** | Sort jobs by deadline in ascending order. Process them sequentially, accumulating finish times. Record the maximum latency. |
| **5. Prove Correctness** | **Exchange Argument**: Consider two adjacent jobs i, j where d_i > d_j but i is scheduled before j. Swapping them does not increase max latency — contradiction with the assumption that the non-EDF order is optimal. |
| **6. Analyse Complexity** | Sorting: O(n log n). Single scan to compute latencies: O(n). Total: **O(n log n)**. Space: O(1) beyond the input. |

**Pseudocode:**
```text
ALGORITHM ScheduleJobs(Jobs[1..n])
    SORT Jobs in ascending order by Deadline
    current_time ← 0
    max_latency  ← 0
    FOR each job j in Jobs DO
        current_time ← current_time + j.ProcessingTime
        latency ← max(0, current_time − j.Deadline)
        max_latency ← max(max_latency, latency)
    END FOR
    RETURN max_latency
```

---

### 4. Role of Data Structures in the Efficiency of Solution (c)

| Data Structure | Lookup Time | Insert Time | Space | Suitability |
|---|---|---|---|---|
| **Hash Set** | O(1) expected | O(1) expected | O(n) | [Yes] Best for in-memory duplicate detection |
| Balanced BST (e.g., Red-Black Tree) | O(log n) | O(log n) | O(n) | Good when sorted order also needed |
| Sorted Array + Binary Search | O(log n) | O(n) (shifting) | O(n) | Poor for dynamic inserts |
| Unsorted Array (brute-force) | O(n) | O(1) | O(n) | [No] O(n²) total — infeasible for large DB |

**Conclusion**: The hash set is the critical enabler. It transforms the problem from O(n²) brute-force comparisons to O(n) expected time by providing O(1) amortised lookups. For databases too large to fit in RAM, an external merge-sort approach (O(n log n)) with sequential duplicate detection would be used instead.

**Pseudocode:**
```text
ALGORITHM FindDuplicates(Entries[1..n])
    seen ← new HashSet()
    duplicates ← new List()
    FOR each entry e in Entries DO
        IF e EXISTS IN seen THEN
            APPEND e TO duplicates
        ELSE
            INSERT e INTO seen
        END IF
    END FOR
    RETURN duplicates
```

---
---

## Q2. Brute-Force Selection Sort and Bubble Sort

**Given**: Array A = [64, 25, 12, 22, 11], n = 5

---

### 1. Array State After Each Pass

**Selection Sort** — In each pass i, the minimum element from A[i..n-1] is found and swapped with A[i].

```text
Initial : [64, 25, 12, 22, 11]
Pass 1  : [11, 25, 12, 22, 64]   ← min=11 at index 4, swapped with A[0]=64
Pass 2  : [11, 12, 25, 22, 64]   ← min=12 at index 2, swapped with A[1]=25
Pass 3  : [11, 12, 22, 25, 64]   ← min=22 at index 3, swapped with A[2]=25
Pass 4  : [11, 12, 22, 25, 64]   ← min=25 at index 3, already in position (no swap)
```

**Bubble Sort** — In each pass, adjacent pairs are compared and swapped if out of order. The largest unsorted element "bubbles up" to its correct position.

```text
Initial : [64, 25, 12, 22, 11]
Pass 1  : [25, 12, 22, 11, 64]   ← 64 bubbles to position 4  (4 swaps)
Pass 2  : [12, 22, 11, 25, 64]   ← 25 bubbles to position 3  (3 swaps)
Pass 3  : [12, 11, 22, 25, 64]   ← 22 bubbles to position 2  (1 swap)
Pass 4  : [11, 12, 22, 25, 64]   ← 12 bubbles to position 1  (1 swap)
```

---

### 2. Exact Count of Comparisons and Swaps

| Metric | Selection Sort | Bubble Sort |
|---|---|---|
| **Comparisons** | 10 | 10 |
| **Swaps** | 3 | 9 |
| **Theoretical comparisons** | n(n-1)/2 = 10 ✓ | n(n-1)/2 = 10 ✓ |

- **Selection Sort**: Always performs exactly n(n-1)/2 = 10 comparisons. It performs at most n-1 = 4 swaps (here 3, since pass 4 needed no swap).
- **Bubble Sort**: Also performs 10 comparisons (naive version without early termination). However, it performs 9 swaps — far more than Selection Sort because every out-of-order adjacent pair triggers a swap.

---

### 3. Best-Case and Worst-Case Comparison Counts (General n)

| Algorithm | Best Case | Worst Case | Swaps (Best) | Swaps (Worst) |
|---|---|---|---|---|
| **Selection Sort** | n(n-1)/2 = Θ(n²) | n(n-1)/2 = Θ(n²) | 0 | n-1 |
| **Bubble Sort (naive)** | n(n-1)/2 = Θ(n²) | n(n-1)/2 = Θ(n²) | 0 | n(n-1)/2 |
| **Bubble Sort (optimised)** | n-1 = Θ(n) | n(n-1)/2 = Θ(n²) | 0 | n(n-1)/2 |

**Derivation**: Both algorithms use nested loops where the inner loop runs:
- Pass 0: (n-1) comparisons
- Pass 1: (n-2) comparisons
- ...
- Pass n-2: 1 comparison

Total = (n-1) + (n-2) + ... + 1 = **n(n-1)/2**

This sum is Θ(n²) and is independent of input order for the standard (non-optimised) implementations.

*Note*: An optimised Bubble Sort can terminate early if no swaps occur in a pass, giving Θ(n) best case on already-sorted input. The standard version implemented here does not include this optimisation, matching the brute-force definition.

---

### 4. Why Both Are Classified as Brute-Force

Both algorithms are classified as **brute-force** because:

1. **No problem decomposition**: Unlike Merge Sort (divide-and-conquer) or Heap Sort (transform-and-conquer), neither algorithm breaks the problem into smaller sub-problems.
2. **Exhaustive scanning**: Both scan through elements using the most direct, straightforward approach — simply iterating and comparing every relevant pair.
3. **No exploitation of structure**: They do not leverage any mathematical insight, data transformation, or preprocessing to reduce work. Every comparison in the inner loop must be performed regardless of input characteristics.
4. **Different mechanics, same philosophy**:
   - Selection Sort scans for the global minimum in the unsorted portion.
   - Bubble Sort repeatedly swaps adjacent out-of-order pairs.
   - Both are "obvious" algorithms that a beginner would devise — the hallmark of brute-force.

---

### 5. Implementation (C Code)

**Pseudocode:**
```text
ALGORITHM SelectionSort(A[0..n-1])
    FOR i ← 0 TO n-2 DO
        min_idx ← i
        FOR j ← i+1 TO n-1 DO
            IF A[j] < A[min_idx] THEN min_idx ← j
        END FOR
        SWAP A[i] AND A[min_idx]
    END FOR

ALGORITHM BubbleSort(A[0..n-1])
    FOR i ← 0 TO n-2 DO
        FOR j ← 0 TO n-2-i DO
            IF A[j] > A[j+1] THEN SWAP A[j] AND A[j+1]
        END FOR
    END FOR
```

**C Implementation** (file: `2/v/q2_sorting.c`):
- Language: C (ISO C99)
- Data structure: In-place integer array (no auxiliary storage)
- Design technique: Iterative brute-force with nested loops
- Space complexity: O(1) — only loop counters and a temp variable for swaps

**Programmatic Output Verification**:
```text
Selection Sort — Comparisons: 10, Swaps: 3  ✓ matches hand-trace
Bubble Sort    — Comparisons: 10, Swaps: 9  ✓ matches hand-trace
Both produce sorted result: [11, 12, 22, 25, 64]  ✓
```

---
---

## Q3. Exhaustive Search for the 0/1 Knapsack Problem

**Given**: Items = {(w=2,v=3), (w=3,v=4), (w=4,v=5), (w=5,v=6)}, Capacity W = 8

---

### 1. Enumeration of All Feasible Subsets

Using bit-masking, each integer from 0 to 2⁴-1 = 15 represents a unique subset. Bit j = 1 means item j+1 is included.

| Mask (decimal) | Binary | Items Included | Total Weight | Total Value | Feasible? |
|---|---|---|---|---|---|
| 0 | 0000 | ∅ (empty set) | 0 | 0 | [Yes] |
| 1 | 0001 | {Item 1} | 2 | 3 | [Yes] |
| 2 | 0010 | {Item 2} | 3 | 4 | [Yes] |
| 3 | 0011 | {Item 1, 2} | 5 | 7 | [Yes] |
| 4 | 0100 | {Item 3} | 4 | 5 | [Yes] |
| 5 | 0101 | {Item 1, 3} | 6 | 8 | [Yes] |
| 6 | 0110 | {Item 2, 3} | 7 | 9 | [Yes] |
| 7 | 0111 | {Item 1, 2, 3} | 9 | 12 | [No] (9 > 8) |
| 8 | 1000 | {Item 4} | 5 | 6 | [Yes] |
| 9 | 1001 | {Item 1, 4} | 7 | 9 | [Yes] |
| **10** | **1010** | **{Item 2, 4}** | **8** | **10** | **[Yes] OPTIMAL** |
| 11 | 1011 | {Item 1, 2, 4} | 10 | 13 | [No] (10 > 8) |
| 12 | 1100 | {Item 3, 4} | 9 | 11 | [No] (9 > 8) |
| 13 | 1101 | {Item 1, 3, 4} | 11 | 14 | [No] (11 > 8) |
| 14 | 1110 | {Item 2, 3, 4} | 12 | 15 | [No] (12 > 8) |
| 15 | 1111 | {Item 1, 2, 3, 4} | 14 | 18 | [No] (14 > 8) |

**Optimal Solution**: Mask = 10 (binary 1010) → Items 2 and 4 → Weight = 3+5 = 8, Value = 4+6 = **10**

---

### 2. Formal Time Complexity Analysis

**Theorem**: The exhaustive-search approach for 0/1 Knapsack runs in **Θ(n · 2ⁿ)** time.

**Proof**:
- There are exactly 2ⁿ possible subsets of n items (each item is either included or excluded — 2 choices per item).
- For each subset, we must iterate through all n items to:
  - Check which items are included (via bit-test: `mask & (1 << j)`)
  - Sum their weights and values
- Therefore, the total number of operations is: n × 2ⁿ

**Growth table**:

| n | 2ⁿ (subsets) | n × 2ⁿ (operations) | Approx. time at 10⁸ ops/sec |
|---|---|---|---|
| 10 | 1,024 | 10,240 | < 1 ms |
| 20 | 1,048,576 | ~20 million | ~0.2 sec |
| 25 | 33,554,432 | ~838 million | ~8 sec |
| 30 | 1,073,741,824 | ~32 billion | ~5 min |
| 40 | ~1.1 × 10¹² | ~44 trillion | ~5 days |

**Space Complexity**: O(1) auxiliary — only the mask counter, running weight/value sums, and the current best are stored.

---

### 3. Bit-Masking Implementation (C Code)

**Implementation Details**:
- **Language**: C (ISO C99)
- **Data Structure**: Array of structs (`Item` with `weight` and `value` fields)
- **Design Technique**: Bit-masking for subset enumeration
  - Each integer `mask` from 0 to 2ⁿ−1 represents a subset
  - The expression `mask & (1LL << j)` tests if item j is in the subset
  - `1LL` (long long) is used instead of `1` to support n up to 62 without integer overflow
- **Programming Strategy**: Iterative (not recursive) — a single outer loop over all masks with an inner loop over all items. This avoids recursion overhead and stack-depth limitations.
- **Space**: O(1) extra — no recursion stack, no memoisation table

**Core Algorithm:**
```c
int knapsack_exhaustive(Item items[], int n, int W) {
    int max_value = 0;
    long long total_subsets = 1LL << n;    // 2^n

    for (long long mask = 0; mask < total_subsets; mask++) {
        int current_weight = 0, current_value = 0;
        for (int j = 0; j < n; j++) {
            if (mask & (1LL << j)) {       // is item j included?
                current_weight += items[j].weight;
                current_value  += items[j].value;
            }
        }
        if (current_weight <= W && current_value > max_value)
            max_value = current_value;
    }
    return max_value;
}
```

See `3/iii/q3_knapsack.c` for the full implementation with trace output and benchmarking.

---

### 4. Experimental Evaluation — Running Time Benchmarks

**Methodology**:
- 25 items generated with deterministic pseudo-random weights (1–20) and values (1–50), seed = 42.
- Capacity W = (sum of first n weights) / 2 for each test to ensure a non-trivial instance.
- Compiled with `gcc -O0` (no optimisation) to reflect true algorithmic cost.
- Times measured using `clock()` (CPU time).

**Results**:

| n | Subsets (2ⁿ) | Measured Time (s) | Ratio to previous |
|---|---|---|---|
| 5 | 32 | 0.000006 | — |
| 10 | 1,024 | 0.000191 | 31.8× |
| 15 | 32,768 | 0.006296 | 33.0× |
| 20 | 1,048,576 | 0.267110 | 42.4× |
| 25 | 33,554,432 | 8.241428 | 30.9× |

**Analysis**:
- The ratio between successive measurements (where n increases by 5) clusters around **~32×**, which matches the theoretical expectation of 2⁵ = 32.
- The slight deviations (e.g., 42.4× for n=15→20) are due to cache effects and measurement granularity at smaller n values.
- The empirical curve closely tracks the theoretical O(2ⁿ) curve on a log-scale plot (see `3/iv/knapsack_plot.png`).

---

### 5. Practical Limits & Contrast with Dynamic Programming

**Practical Limits of Exhaustive Search**:
- The computation time **doubles with each additional item**.
- Beyond n ≈ 25–30, exhaustive search becomes impractical on commodity hardware.
- At n = 50, there would be ~10¹⁵ subsets — requiring years of computation.
- The approach is **complete** (guaranteed to find the optimal solution) but **not scalable**.

**Comparison with Dynamic Programming**:

| Criterion | Exhaustive Search | Dynamic Programming |
|---|---|---|
| **Time Complexity** | O(n · 2ⁿ) — exponential | O(n · W) — pseudo-polynomial |
| **Space Complexity** | O(1) auxiliary | O(n · W) for the DP table |
| **Optimality** | Always optimal | Always optimal |
| **Scalability** | Fails for n > 25–30 | Works well when W is moderate |
| **When DP wins** | — | Most practical cases (n and W both manageable) |
| **When Exhaustive wins** | — | When W is astronomically large (DP table too big for memory) |

**Key Insight**: DP trades space for time. Its O(n·W) complexity is polynomial in n and W individually, but W can itself be exponential in the input size (number of bits to represent W), making DP technically pseudo-polynomial. For the given problem (n=4, W=8), DP would use a 4×8 = 32-cell table vs. 2⁴ = 16 subsets — roughly comparable. The advantage of DP becomes dramatic as n grows past 20.

---


---

## Appendix: Console Execution Outputs

### Q1 Output
![Q1 Terminal Output](1/v/q1_output.png)

### Q2 Output
![Q2 Terminal Output](2/vi/q2_output.png)

### Q3 Output
![Q3 Terminal Output](3/vi/q3_output.png)
