//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_VALUE 100

int main() {
    int num_items, i, j;
    int values[MAX_ITEMS], weights[MAX_ITEMS];
    int knapsack_capacity, current_capacity, current_value;
    int **knapsack;

    // Generate random values and weights for items
    srand(time(NULL));
    for (i = 0; i < MAX_ITEMS; i++) {
        values[i] = rand() % MAX_VALUE;
        weights[i] = rand() % MAX_VALUE;
    }

    // Get knapsack capacity from user
    printf("Enter knapsack capacity: ");
    scanf("%d", &knapsack_capacity);

    // Initialize knapsack array
    knapsack = (int **) malloc(MAX_ITEMS * sizeof(int *));
    for (i = 0; i < MAX_ITEMS; i++) {
        knapsack[i] = (int *) malloc(MAX_VALUE * sizeof(int));
        for (j = 0; j < MAX_VALUE; j++) {
            knapsack[i][j] = 0;
        }
    }

    // Run greedy algorithm to fill knapsack
    current_capacity = 0;
    current_value = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (weights[i] <= current_capacity) {
            current_value += values[i];
            current_capacity += weights[i];
            knapsack[i][current_capacity] = 1;
        }
    }

    // Print results
    printf("Knapsack capacity: %d\n", knapsack_capacity);
    printf("Total value: %d\n", current_value);
    for (i = 0; i < MAX_ITEMS; i++) {
        if (knapsack[i][knapsack_capacity - 1] == 1) {
            printf("Item %d included in knapsack\n", i);
        }
    }

    // Free memory
    for (i = 0; i < MAX_ITEMS; i++) {
        free(knapsack[i]);
    }
    free(knapsack);

    return 0;
}