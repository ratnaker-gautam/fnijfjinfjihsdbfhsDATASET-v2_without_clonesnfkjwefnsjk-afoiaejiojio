//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 20
#define MAX_VALUE 100

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Generate random values for items
    int values[MAX_ITEMS];
    for (int i = 0; i < MAX_ITEMS; i++) {
        values[i] = rand() % MAX_VALUE;
    }

    // Initialize variables for greedy algorithm
    int knapsack_capacity = rand() % MAX_VALUE + 1;
    int current_capacity = 0;
    int current_value = 0;

    // Print initial state
    printf("Initial state:\n");
    printf("Knapsack capacity: %d\n", knapsack_capacity);
    printf("Items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%d: %d\n", i, values[i]);
    }

    // Perform greedy algorithm
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (values[i] <= knapsack_capacity - current_capacity) {
            current_capacity += values[i];
            current_value += values[i];
            printf("Item %d added to knapsack (value %d, capacity %d)\n", i, values[i], knapsack_capacity);
        }
    }

    // Print final state
    printf("\nFinal state:\n");
    printf("Knapsack capacity: %d\n", knapsack_capacity);
    printf("Items in knapsack:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (values[i] <= knapsack_capacity - current_capacity) {
            printf("%d: %d\n", i, values[i]);
        }
    }
    printf("Total value of items in knapsack: %d\n", current_value);

    return 0;
}