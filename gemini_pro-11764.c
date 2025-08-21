//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of items
#define MAX_ITEMS 100

// Define the maximum weight capacity of the knapsack
#define MAX_WEIGHT 1000

// Define the structure of an item
typedef struct item {
    int weight;
    int value;
} item;

// Define the function to compare items by value per unit weight
int compare_items(const void *a, const void *b) {
    item *item1 = (item *)a;
    item *item2 = (item *)b;
    return (item2->value / item2->weight) - (item1->value / item1->weight);
}

// Define the function to solve the knapsack problem using a greedy algorithm
int knapsack_greedy(item items[], int n, int W) {
    // Sort the items by value per unit weight in decreasing order
    qsort(items, n, sizeof(item), compare_items);

    // Initialize the total weight and value of the knapsack
    int total_weight = 0;
    int total_value = 0;

    // Iterate over the items
    for (int i = 0; i < n; i++) {
        // If the total weight of the knapsack is less than the maximum weight capacity
        if (total_weight + items[i].weight <= W) {
            // Add the item to the knapsack
            total_weight += items[i].weight;
            total_value += items[i].value;
        } else {
            // The item cannot fit into the knapsack, so break out of the loop
            break;
        }
    }

    // Return the total value of the knapsack
    return total_value;
}

// Define the main function
int main() {
    // Initialize the array of items
    item items[] = {
        {10, 60},
        {20, 100},
        {30, 120},
        {40, 150},
        {50, 200}
    };

    // Get the number of items
    int n = sizeof(items) / sizeof(item);

    // Get the maximum weight capacity of the knapsack
    int W = 50;

    // Solve the knapsack problem using a greedy algorithm
    int max_value = knapsack_greedy(items, n, W);

    // Print the maximum value of the knapsack
    printf("The maximum value of the knapsack is: %d\n", max_value);

    return 0;
}