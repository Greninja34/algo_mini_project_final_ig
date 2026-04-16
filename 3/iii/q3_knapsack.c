/*
 * ============================================================================
 * Q3 - Exhaustive Search for the 0/1 Knapsack Problem (Bit-Masking)
 * ============================================================================
 * Problem:  Given n items, each with weight w_i and value v_i, and a knapsack
 *           with capacity W, find the subset of items that maximises total
 *           value without exceeding W.
 *
 * Test case: Items = {(2,3), (3,4), (4,5), (5,6)},  W = 8
 *
 * Design Strategy:   Exhaustive Search (enumerate all 2^n subsets)
 * Implementation:    Bit-masking — each integer from 0 to 2^n - 1 encodes a
 *                    unique subset.  Bit j of mask i is 1 iff item j is
 *                    included.
 *
 * Data Structures:
 *   - Array of structs (Item) for item weights and values.
 *   - A single long long integer ('mask') to represent subset membership
 *     via bitwise operations, eliminating the need for auxiliary boolean
 *     arrays and reducing memory overhead to O(1) extra space.
 *
 * Complexity Analysis:
 *   Time  : O(n * 2^n)
 *           There are 2^n subsets.  For each subset, we iterate through all
 *           n items to compute the total weight and value.  Therefore the
 *           total work is n * 2^n.
 *   Space : O(1) auxiliary (beyond the input array).
 *           The bit-mask itself is a single integer; no recursion stack or
 *           memoisation table is needed.
 *
 * Contrast with Dynamic Programming (DP):
 *   DP solves the same problem in O(n * W) time and O(n * W) space using a
 *   2D table.  When W is small (pseudo-polynomial), DP is vastly faster.
 *   However, when W is exponentially large, the exhaustive approach may
 *   actually be competitive.  Exhaustive search has the advantage of O(1)
 *   space, whereas DP requires O(n * W) space which can be prohibitive
 *   for large W.
 *
 * Practical Limits:
 *   - n = 20  =>  ~1 million subsets   => runs in milliseconds
 *   - n = 25  =>  ~33 million subsets  => runs in seconds
 *   - n = 30  =>  ~1 billion subsets   => runs in minutes
 *   - n = 40  =>  ~1 trillion subsets  => infeasible on commodity hardware
 *   Each additional item doubles the computation time.
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* ---- Item structure ---- */
typedef struct {
    int weight;
    int value;
} Item;

/*
 * knapsack_exhaustive()
 * ---------------------
 * Enumerates all 2^n subsets using bit-masking and returns the maximum
 * achievable value within capacity W.
 *
 * Parameters:
 *   items[] - array of Item structs
 *   n       - number of items
 *   W       - knapsack capacity
 *
 * Returns: maximum value achievable
 */
int knapsack_exhaustive(Item items[], int n, int W) {
    int max_value = 0;
    long long total_subsets = 1LL << n;  /* 2^n subsets */

    for (long long mask = 0; mask < total_subsets; mask++) {
        int current_weight = 0;
        int current_value  = 0;

        /* Check each bit of the mask to decide item inclusion */
        for (int j = 0; j < n; j++) {
            if (mask & (1LL << j)) {
                current_weight += items[j].weight;
                current_value  += items[j].value;
            }
        }

        /* Update best if this subset is feasible and better */
        if (current_weight <= W && current_value > max_value) {
            max_value = current_value;
        }
    }
    return max_value;
}

/*
 * knapsack_trace()
 * ----------------
 * Same as knapsack_exhaustive, but prints every feasible subset and
 * highlights the optimal one.  Suitable only for small n (demonstration).
 *
 * This function satisfies sub-question 1: "Enumerate all feasible subsets
 * and identify the optimal solution."
 */
int knapsack_trace(Item items[], int n, int W) {
    int max_value = 0;
    long long best_mask = 0;
    long long total_subsets = 1LL << n;

    printf("\n");
    printf("============================================================\n");
    printf("  Q3: 0/1 Knapsack Exhaustive Search (Bit-Masking Trace)\n");
    printf("  Items: ");
    for (int j = 0; j < n; j++) {
        printf("(w=%d, v=%d)", items[j].weight, items[j].value);
        if (j < n - 1) printf(", ");
    }
    printf("\n  Capacity W = %d\n", W);
    printf("============================================================\n\n");

    printf("  %-8s %-6s %-20s %-8s %-8s %-10s\n",
           "Mask", "Bin", "Items Included", "Weight", "Value", "Feasible?");
    printf("  ------------------------------------------------------------------\n");

    for (long long mask = 0; mask < total_subsets; mask++) {
        int current_weight = 0;
        int current_value  = 0;

        /* Build description of included items */
        char items_str[128] = "{";
        int first = 1;

        for (int j = 0; j < n; j++) {
            if (mask & (1LL << j)) {
                current_weight += items[j].weight;
                current_value  += items[j].value;
                if (!first) {
                    int len = 0;
                    while (items_str[len]) len++;
                    sprintf(items_str + len, ", ");
                }
                int len = 0;
                while (items_str[len]) len++;
                sprintf(items_str + len, "Item%d", j + 1);
                first = 0;
            }
        }
        {
            int len = 0;
            while (items_str[len]) len++;
            sprintf(items_str + len, "}");
        }

        /* Print binary representation of mask */
        char bin_str[8];
        for (int b = n - 1; b >= 0; b--) {
            bin_str[n - 1 - b] = (mask & (1LL << b)) ? '1' : '0';
        }
        bin_str[n] = '\0';

        int feasible = (current_weight <= W);

        if (feasible && current_value > max_value) {
            max_value = current_value;
            best_mask = mask;
        }

        printf("  %-8lld %-6s %-20s %-8d %-8d %-10s",
               mask, bin_str, items_str, current_weight, current_value,
               feasible ? "YES" : "NO");

        if (feasible && current_value == max_value && mask == best_mask) {
            printf(" <-- BEST SO FAR");
        }
        printf("\n");
    }

    /* Print the optimal result */
    printf("\n  ------------------------------------------------------------------\n");
    printf("  OPTIMAL SOLUTION\n");
    printf("  Subset Mask  : %lld  (binary: ", best_mask);
    for (int b = n - 1; b >= 0; b--) {
        printf("%d", (best_mask & (1LL << b)) ? 1 : 0);
    }
    printf(")\n");
    printf("  Included     : ");
    int total_w = 0, total_v = 0;
    for (int j = 0; j < n; j++) {
        if (best_mask & (1LL << j)) {
            printf("Item%d(w=%d,v=%d) ", j + 1, items[j].weight, items[j].value);
            total_w += items[j].weight;
            total_v += items[j].value;
        }
    }
    printf("\n  Total Weight : %d / %d\n", total_w, W);
    printf("  Total Value  : %d\n", total_v);
    printf("============================================================\n");

    return max_value;
}

/*
 * ============================================================================
 * BENCHMARKING
 * ============================================================================
 * For sub-question 4:  Experimentally plot running time for n = 5, 10, 15,
 * 20, 25 and compare empirical growth to theoretical O(2^n).
 *
 * Methodology:
 *   1. Generate 25 items with deterministic pseudo-random weights [1..20]
 *      and values [1..50] using seed 42 for reproducibility.
 *   2. For each test size n, set W = (sum of first n weights) / 2 to
 *      ensure a non-trivial problem instance.
 *   3. Measure wall-clock CPU time using clock().
 *   4. Output results in tab-separated format for plotting with
 *      plot_knapsack.py.
 * ============================================================================
 */
int main(void) {
    /* ------ Part 1: Full trace for the given test case ------ */
    Item test_items[] = {{2, 3}, {3, 4}, {4, 5}, {5, 6}};
    int W_test = 8;
    int n_test = 4;

    knapsack_trace(test_items, n_test, W_test);

    /* ------ Part 2: Benchmark for n = 5, 10, 15, 20, 25 ------ */
    printf("\n============================================================\n");
    printf("  Benchmarking: Exhaustive Search Running Times\n");
    printf("============================================================\n");
    printf("  %-5s %-15s %-15s\n", "n", "Time (sec)", "Subsets (2^n)");
    printf("  ------------------------------------------\n");

    int ns[] = {5, 10, 15, 20, 25};
    int num_tests = 5;

    /* Generate items with a fixed seed for reproducibility */
    srand(42);
    Item bench_items[25];
    for (int i = 0; i < 25; i++) {
        bench_items[i].weight = (rand() % 20) + 1;   /* weights 1..20  */
        bench_items[i].value  = (rand() % 50) + 1;   /* values  1..50  */
    }

    for (int t = 0; t < num_tests; t++) {
        int n = ns[t];

        /* Set capacity W = half the total weight of first n items */
        int W_bench = 0;
        for (int j = 0; j < n; j++) {
            W_bench += bench_items[j].weight;
        }
        W_bench /= 2;

        clock_t start = clock();
        knapsack_exhaustive(bench_items, n, W_bench);
        clock_t end   = clock();

        double cpu_time = ((double)(end - start)) / CLOCKS_PER_SEC;
        printf("  %-5d %-15.6f %-15lld\n", n, cpu_time, 1LL << n);
    }

    printf("  ------------------------------------------\n");
    printf("  Note: Each increment of n doubles the number of subsets,\n");
    printf("  confirming the O(n * 2^n) theoretical growth rate.\n");
    printf("============================================================\n");

    return 0;
}
