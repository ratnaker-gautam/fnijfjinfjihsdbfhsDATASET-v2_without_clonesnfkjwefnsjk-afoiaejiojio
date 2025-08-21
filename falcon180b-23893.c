//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10
#define MAX_VALUE 100

int main() {
    int n, i, j;
    int value[MAX_ITEMS];
    int weight[MAX_ITEMS];
    int knapSack[MAX_ITEMS][MAX_VALUE + 1];
    int result[MAX_ITEMS];

    // Initialize the knapsack matrix
    for (i = 0; i < n; i++) {
        for (j = 0; j <= MAX_VALUE; j++) {
            knapSack[i][j] = 0;
        }
    }

    // Build the knapsack matrix
    for (i = 0; i < n; i++) {
        for (j = 0; j <= MAX_VALUE; j++) {
            if (j >= weight[i]) {
                knapSack[i][j] = value[i];
            }
        }
    }

    // Find the maximum value
    int maxValue = knapSack[0][MAX_VALUE];
    int maxIndex = 0;

    // Fill the result array
    for (i = 0; i < n; i++) {
        if (knapSack[i][MAX_VALUE] == maxValue) {
            result[i] = 1;
        } else {
            result[i] = 0;
        }
    }

    printf("The maximum value that can be obtained is %d\n", maxValue);
    printf("The items that should be selected are: ");
    for (i = 0; i < n; i++) {
        if (result[i] == 1) {
            printf("%d ", i + 1);
        }
    }
    printf("\n");

    return 0;
}