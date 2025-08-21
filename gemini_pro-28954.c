//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a fractional knapsack item
typedef struct Item {
    int weight;
    int value;
} Item;

// Function to compare two items based on their value-to-weight ratio
int compareItems(const void *a, const void *b) {
    const Item *itemA = (const Item *) a;
    const Item *itemB = (const Item *) b;

    // Sort items in decreasing order of value-to-weight ratio
    return (itemB->value / itemB->weight) - (itemA->value / itemA->weight);
}

// Function to solve the fractional knapsack problem using a greedy algorithm
double fractionalKnapsack(Item items[], int n, int capacity) {
    // Sort items in decreasing order of value-to-weight ratio
    qsort(items, n, sizeof(Item), compareItems);

    // Initialize the total value and the remaining capacity
    double totalValue = 0.0;
    int remainingCapacity = capacity;

    // Iterate over the items in sorted order
    for (int i = 0; i < n; i++) {
        // If the remaining capacity is 0, break
        if (remainingCapacity == 0) {
            break;
        }

        // If the current item fits in the remaining capacity, add it to the knapsack
        if (items[i].weight <= remainingCapacity) {
            totalValue += items[i].value;
            remainingCapacity -= items[i].weight;
        } else {
            // Otherwise, only add a fraction of the item to the knapsack
            totalValue += (remainingCapacity / (double) items[i].weight) * items[i].value;
            remainingCapacity = 0;
        }
    }

    // Return the total value
    return totalValue;
}

// Main function to test the fractional knapsack problem
int main() {
    // Define the items
    Item items[] = {{10, 60}, {20, 100}, {30, 120}};
    int n = sizeof(items) / sizeof(items[0]);

    // Define the knapsack capacity
    int capacity = 50;

    // Solve the fractional knapsack problem
    double totalValue = fractionalKnapsack(items, n, capacity);

    // Print the total value
    printf("Total value: %.2f\n", totalValue);

    return 0;
}