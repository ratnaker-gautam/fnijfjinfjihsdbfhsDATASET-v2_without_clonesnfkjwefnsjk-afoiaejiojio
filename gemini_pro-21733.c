//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

/* Define the number of items and the maximum capacity of the knapsack. */
#define NUM_ITEMS 5
#define KNAPSACK_CAPACITY 10

/* Define the structure of an item. */
struct item {
    int weight;
    int value;
};

/* Define the structure of a solution. */
struct solution {
    int total_weight;
    int total_value;
    int items[NUM_ITEMS];
};

/* Define the comparison function for sorting items by value-to-weight ratio. */
int compare_items(const void *a, const void *b) {
    struct item *item1 = (struct item *)a;
    struct item *item2 = (struct item *)b;

    return (item2->value / item2->weight) - (item1->value / item1->weight);
}

/* Function to solve the knapsack problem using a greedy algorithm. */
struct solution solve_knapsack(struct item items[], int num_items, int capacity) {
    /* Sort the items by value-to-weight ratio in descending order. */
    qsort(items, num_items, sizeof(struct item), compare_items);

    /* Create a solution structure. */
    struct solution solution;
    solution.total_weight = 0;
    solution.total_value = 0;

    /* Iterate over the items and add them to the knapsack until the capacity is reached. */
    for (int i = 0; i < num_items && solution.total_weight < capacity; i++) {
        /* Add the item to the knapsack. */
        solution.items[i] = 1;
        solution.total_weight += items[i].weight;
        solution.total_value += items[i].value;
    }

    /* Return the solution. */
    return solution;
}

/* Main function. */
int main() {
    /* Define the items. */
    struct item items[] = {
        {2, 3},
        {3, 4},
        {4, 5},
        {5, 6},
        {6, 7}
    };

    /* Solve the knapsack problem. */
    struct solution solution = solve_knapsack(items, NUM_ITEMS, KNAPSACK_CAPACITY);

    /* Print the solution. */
    printf("Total weight: %d\n", solution.total_weight);
    printf("Total value: %d\n", solution.total_value);
    printf("Items included:");
    for (int i = 0; i < NUM_ITEMS; i++) {
        if (solution.items[i]) {
            printf(" %d", i + 1);
        }
    }
    printf("\n");

    return 0;
}