//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items
#define MAX_ITEMS 100

// Define the structure of an item
typedef struct item_t {
    int value;       // The value of the item
    int weight;      // The weight of the item
    double ratio;    // The value-to-weight ratio of the item
} item_t;

// Compare two items by their value-to-weight ratio
int compare_items(const void *a, const void *b) {
    const item_t *item1 = (const item_t *)a;
    const item_t *item2 = (const item_t *)b;

    return item2->ratio - item1->ratio;
}

// Find the optimal solution to the knapsack problem
void knapsack(item_t items[], int num_items, int capacity) {
    // Sort the items by their value-to-weight ratio in descending order
    qsort(items, num_items, sizeof(item_t), compare_items);

    // Initialize the current weight and value of the knapsack
    int current_weight = 0;
    int current_value = 0;

    // Iterate over the items
    for (int i = 0; i < num_items; i++) {
        // If the current weight plus the weight of the item is less than or equal to the capacity, add the item to the knapsack
        if (current_weight + items[i].weight <= capacity) {
            current_weight += items[i].weight;
            current_value += items[i].value;
        } else {
            // Otherwise, break out of the loop
            break;
        }
    }

    // Print the optimal solution
    printf("Optimal solution:\n");
    printf("Total weight: %d\n", current_weight);
    printf("Total value: %d\n", current_value);
}

// Main function
int main() {
    // Define the items
    item_t items[] = {
        {10, 2},
        {5, 3},
        {15, 5},
        {7, 7},
        {6, 1},
        {18, 4},
        {3, 1},
    };

    // Get the number of items
    int num_items = sizeof(items) / sizeof(item_t);

    // Get the capacity of the knapsack
    int capacity = 15;

    // Find the optimal solution to the knapsack problem
    knapsack(items, num_items, capacity);

    return 0;
}