//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

// Structure to represent an item
typedef struct item {
    int value;
    int weight;
} item;

// Function to compare two items based on their value-to-weight ratio
int compare_items(const void *a, const void *b) {
    const item *item1 = (const item *)a;
    const item *item2 = (const item *)b;
    return (item2->value / item2->weight) - (item1->value / item1->weight);
}

// Function to perform fractional knapsack using greedy algorithm
int fractional_knapsack(item items[], int n, int capacity) {
    // Sort items in decreasing order of value-to-weight ratio
    qsort(items, n, sizeof(item), compare_items);

    // Initialize total value and remaining capacity
    int total_value = 0;
    int remaining_capacity = capacity;

    // Iterate through items and add them to the knapsack
    for (int i = 0; i < n; i++) {
        // If the remaining capacity is greater than or equal to the weight of the item,
        // add the entire item to the knapsack
        if (remaining_capacity >= items[i].weight) {
            total_value += items[i].value;
            remaining_capacity -= items[i].weight;
        }
        // Otherwise, add a fraction of the item to the knapsack
        else {
            total_value += (items[i].value / items[i].weight) * remaining_capacity;
            remaining_capacity = 0;
        }
    }

    // Return the total value of the items in the knapsack
    return total_value;
}

// Driver code to test the fractional knapsack algorithm
int main() {
    // Create an array of items
    item items[] = {{60, 10}, {100, 20}, {120, 30}};
    int n = sizeof(items) / sizeof(items[0]);

    // Set the capacity of the knapsack
    int capacity = 50;

    // Print the total value of the items in the knapsack
    printf("Total value: %d\n", fractional_knapsack(items, n, capacity));

    return 0;
}