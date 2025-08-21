//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of items
#define MAX_ITEMS 10

// Define the structure of an item
typedef struct {
    int value;
    int weight;
} Item;

// Define the comparison function for sorting items by value-to-weight ratio
int compare_items(const void *a, const void *b) {
    const Item *item1 = (const Item *)a;
    const Item *item2 = (const Item *)b;

    return (item2->value / item2->weight) - (item1->value / item1->weight);
}

// Greedy algorithm for the knapsack problem
int knapsack(Item items[], int n, int capacity) {
    // Sort the items by value-to-weight ratio in descending order
    qsort(items, n, sizeof(Item), compare_items);

    // Initialize the current weight and total value
    int current_weight = 0;
    int total_value = 0;

    // Iterate over the items
    for (int i = 0; i < n; i++) {
        // If the current weight plus the weight of the item is less than or equal to the capacity, add the item to the knapsack
        if (current_weight + items[i].weight <= capacity) {
            current_weight += items[i].weight;
            total_value += items[i].value;
        }
        // Otherwise, break the loop
        else {
            break;
        }
    }

    // Return the total value
    return total_value;
}

// Main function
int main() {
    // Define the items
    Item items[] = {
        {10, 2},
        {5, 3},
        {15, 5},
        {7, 7},
        {6, 1},
        {18, 4},
        {3, 1},
        {2, 2},
        {1, 3},
        {9, 4}
    };

    // Define the number of items
    int n = sizeof(items) / sizeof(Item);

    // Define the capacity of the knapsack
    int capacity = 15;

    // Solve the knapsack problem using the greedy algorithm
    int total_value = knapsack(items, n, capacity);

    // Print the total value
    printf("The total value of the items in the knapsack is: %d\n", total_value);

    return 0;
}