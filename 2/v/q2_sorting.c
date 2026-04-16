/*
 * ============================================================================
 * Q2 - Brute-Force Selection Sort and Bubble Sort
 * ============================================================================
 * Problem:  Sort the array A = [64, 25, 12, 22, 11] using both Selection Sort
 *           and Bubble Sort.  Trace every pass, count comparisons and swaps,
 *           and verify the hand-traced results programmatically.
 *
 * Design Strategy:   Brute-Force (exhaustive pairwise examination)
 * Data Structures:   In-place integer array (no auxiliary storage)
 * Programming Lang:  C (ISO C99)
 *
 * Complexity Summary (for an input of size n):
 * +-----------------+-------------------+-------------------+---------+
 * | Algorithm       | Comparisons       | Swaps (worst)     | Space   |
 * +-----------------+-------------------+-------------------+---------+
 * | Selection Sort  | n(n-1)/2 always   | n-1 (worst)       | O(1)    |
 * | Bubble Sort     | n(n-1)/2 (naive)  | n(n-1)/2 (worst)  | O(1)    |
 * +-----------------+-------------------+-------------------+---------+
 *
 * Both algorithms are O(n^2) in worst AND best case (for the naive versions
 * implemented here without early-termination optimisations).
 *
 * Why "brute-force"?
 *   Neither algorithm reduces the problem size via decomposition (like
 *   Merge Sort's divide-and-conquer) or leverages data transformation
 *   (like Heap Sort's transform-and-conquer).  Instead, they directly
 *   iterate over all elements, making pairwise comparisons — the most
 *   straightforward ("brute") approach to ordering.
 * ============================================================================
 */

#include <stdio.h>
#include <string.h>   /* for memcpy */

/* ---- Helper: print an integer array in bracketed format ---- */
void printArray(int arr[], int size) {
    printf("[");
    for (int i = 0; i < size; i++) {
        printf("%d", arr[i]);
        if (i < size - 1) printf(", ");
    }
    printf("]");
}

/* ---- Helper: print a divider line ---- */
void printDivider(void) {
    printf("----------------------------------------------------\n");
}

/*
 * ============================================================================
 * SELECTION SORT
 * ============================================================================
 * Algorithm (pseudocode):
 *   FOR i <- 0 TO n-2 DO
 *       min_idx <- i
 *       FOR j <- i+1 TO n-1 DO
 *           IF A[j] < A[min_idx] THEN min_idx <- j
 *       END FOR
 *       SWAP A[i] AND A[min_idx]
 *   END FOR
 *
 * Key idea:
 *   In each pass i, scan the unsorted portion [i .. n-1] to find the minimum
 *   element, then swap it into position i.  After n-1 passes the array is
 *   sorted.
 *
 * Complexity analysis:
 *   Comparisons : The inner loop runs (n-1) + (n-2) + ... + 1 = n(n-1)/2
 *                 times regardless of input order  =>  Theta(n^2).
 *   Swaps       : At most one swap per outer-loop iteration  =>  O(n).
 *                 Best case (already sorted): 0 swaps (when min_idx == i).
 *                 Worst case: n-1 swaps.
 *   Space       : O(1) auxiliary (in-place).
 * ============================================================================
 */
void selectionSort(int arr[], int n) {
    int comparisons = 0, swaps = 0;

    printf("\n");
    printDivider();
    printf("  SELECTION SORT TRACE\n");
    printDivider();
    printf("Initial Array : ");
    printArray(arr, n);
    printf("\n\n");

    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;

        /* Scan the unsorted portion for the minimum element */
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }

        /* Swap only if the minimum is not already in position */
        if (min_idx != i) {
            int temp    = arr[min_idx];
            arr[min_idx] = arr[i];
            arr[i]       = temp;
            swaps++;
            printf("  Pass %d : ", i + 1);
            printArray(arr, n);
            printf("   (Swapped A[%d]=%d <-> A[%d]=%d)\n",
                   i, arr[min_idx], min_idx, arr[i]);
        } else {
            printf("  Pass %d : ", i + 1);
            printArray(arr, n);
            printf("   (No swap needed)\n");
        }
    }

    printf("\n  Total Comparisons : %d\n", comparisons);
    printf("  Total Swaps       : %d\n", swaps);
    printf("  Theoretical comparisons for n=%d : n(n-1)/2 = %d\n",
           n, n * (n - 1) / 2);
    printDivider();
}

/*
 * ============================================================================
 * BUBBLE SORT
 * ============================================================================
 * Algorithm (pseudocode):
 *   FOR i <- 0 TO n-2 DO
 *       FOR j <- 0 TO n-2-i DO
 *           IF A[j] > A[j+1] THEN
 *               SWAP A[j] AND A[j+1]
 *           END IF
 *       END FOR
 *   END FOR
 *
 * Key idea:
 *   In each pass, adjacent elements are compared and swapped if out of order.
 *   After pass i, the i-th largest element "bubbles up" to its correct
 *   position at the end of the array.
 *
 * Complexity analysis:
 *   Comparisons : (n-1) + (n-2) + ... + 1 = n(n-1)/2  =>  Theta(n^2)
 *                 (for this naive version without early termination).
 *   Swaps       : Best case (already sorted): 0 swaps.
 *                 Worst case (reverse sorted): n(n-1)/2 swaps  =>  O(n^2).
 *   Space       : O(1) auxiliary (in-place).
 *
 * Note: An optimised Bubble Sort can terminate early if no swaps occur in a
 *       pass (best case O(n)), but this implementation uses the standard
 *       brute-force variant to match the assignment requirements.
 * ============================================================================
 */
void bubbleSort(int arr[], int n) {
    int comparisons = 0, swaps = 0;

    printf("\n");
    printDivider();
    printf("  BUBBLE SORT TRACE\n");
    printDivider();
    printf("Initial Array : ");
    printArray(arr, n);
    printf("\n\n");

    for (int i = 0; i < n - 1; i++) {
        int pass_swaps = 0;

        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                int temp   = arr[j];
                arr[j]     = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
                pass_swaps++;
            }
        }

        printf("  Pass %d : ", i + 1);
        printArray(arr, n);
        printf("   (%d swap(s) in this pass)\n", pass_swaps);
    }

    printf("\n  Total Comparisons : %d\n", comparisons);
    printf("  Total Swaps       : %d\n", swaps);
    printf("  Theoretical comparisons for n=%d : n(n-1)/2 = %d\n",
           n, n * (n - 1) / 2);
    printDivider();
}

/*
 * ============================================================================
 * MAIN — Run both sorts on A = [64, 25, 12, 22, 11] and display traces
 * ============================================================================
 */
int main(void) {
    int original[] = {64, 25, 12, 22, 11};
    int n = sizeof(original) / sizeof(original[0]);

    printf("============================================================\n");
    printf("  Q2: Brute-Force Selection Sort & Bubble Sort\n");
    printf("  Input Array : ");
    printArray(original, n);
    printf("   (n = %d)\n", n);
    printf("============================================================\n");

    /* Work on copies so each algorithm gets the original input */
    int arr1[5], arr2[5];
    memcpy(arr1, original, sizeof(original));
    memcpy(arr2, original, sizeof(original));

    selectionSort(arr1, n);
    bubbleSort(arr2, n);

    /* Verify both produced the same sorted result */
    printf("\nVerification:\n");
    printf("  Selection Sort result : ");
    printArray(arr1, n);
    printf("\n  Bubble Sort result    : ");
    printArray(arr2, n);
    printf("\n");

    return 0;
}
