//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

// Function to compare two intervals by their finish times
int compareInterval(const void *a, const void *b) {
    const int *interval1 = (const int *)a;
    const int *interval2 = (const int *)b;

    return interval1[1] - interval2[1];
}

// Function to find the maximum number of non-overlapping intervals
int maxNonOverlappingIntervals(int intervals[][2], int n) {
    // Sort the intervals by their finish times
    qsort(intervals, n, sizeof(intervals[0]), compareInterval);

    // Initialize the count of non-overlapping intervals
    int count = 1;

    // Initialize the last interval considered
    int last_interval[2] = {intervals[0][0], intervals[0][1]};

    // Iterate over the remaining intervals
    for (int i = 1; i < n; i++) {
        // If the current interval does not overlap with the last interval considered
        if (intervals[i][0] >= last_interval[1]) {
            // Update the count of non-overlapping intervals
            count++;

            // Update the last interval considered
            last_interval[0] = intervals[i][0];
            last_interval[1] = intervals[i][1];
        }
    }

    // Return the count of non-overlapping intervals
    return count;
}

// Driver code
int main() {
    // Initialize the intervals
    int intervals[][2] = {{1, 2}, {2, 3}, {3, 4}, {5, 6}, {7, 8}, {9, 10}};

    // Find the maximum number of non-overlapping intervals
    int n = sizeof(intervals) / sizeof(intervals[0]);
    int max_intervals = maxNonOverlappingIntervals(intervals, n);

    // Print the maximum number of non-overlapping intervals
    printf("The maximum number of non-overlapping intervals is: %d\n", max_intervals);

    return 0;
}