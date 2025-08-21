//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
    int weight;
} Item;

typedef struct {
    Item* items;
    int capacity;
    int itemCount;
} Knapsack;

// Function to compare two items based on their value-to-weight ratio
int compare(const void* a, const void* b) {
    double ratio1 = (double)((Item*)a)->value / (double)((Item*)a)->weight;
    double ratio2 = (double)((Item*)b)->value / (double)((Item*)b)->weight;
    return (ratio1 < ratio2) ? 1 : -1; // Sort in descending order
}

// Function to perform the Greedy algorithm for the knapsack problem
void greedyKnapsack(Knapsack knapsack) {
    double totalValue = 0.0; // Total value of knapsack
    int remainingCapacity = knapsack.capacity; // Remaining capacity of knapsack
    
    // Sort items based on value-to-weight ratio
    qsort(knapsack.items, knapsack.itemCount, sizeof(Item), compare);
    
    printf("Items taken:\n");
    
    // Iterate through each item
    for (int i = 0; i < knapsack.itemCount; ++i) {
        if (remainingCapacity <= 0) break; // Stop if the knapsack is full
        
        Item currentItem = knapsack.items[i];
        
        // If the item can fit entirely in the knapsack
        if (currentItem.weight <= remainingCapacity) {
            remainingCapacity -= currentItem.weight; // Decrease remaining capacity
            totalValue += currentItem.value; // Add the value of the item
            printf("Item [%d]: Weight = %d, Value = %d (entirely)\n", i, currentItem.weight, currentItem.value);
        } else {
            // Item can only partially fit
            double fraction = (double)remainingCapacity / (double)currentItem.weight;
            totalValue += currentItem.value * fraction; // Add partial value
            printf("Item [%d]: Weight = %d, Value = %.2f (partially)\n", i, currentItem.weight, currentItem.value * fraction);
            remainingCapacity = 0; // Knapsack is now full
        }
    }

    printf("Total value in the knapsack: %.2f\n", totalValue);
}

int main() {
    // Initialize a sample knapsack with items
    int itemCount = 5;
    Item items[] = {
        {60, 10},   // Value = 60, Weight = 10
        {100, 20},  // Value = 100, Weight = 20
        {120, 30},  // Value = 120, Weight = 30
        {240, 40},  // Value = 240, Weight = 40
        {120, 15}   // Value = 120, Weight = 15
    };

    Knapsack knapsack;
    knapsack.items = items;
    knapsack.capacity = 50; // Capacity of knapsack
    knapsack.itemCount = itemCount;

    printf("Greedy Knapsack Problem Solving\n");
    printf("=================================\n");
    greedyKnapsack(knapsack);

    return 0;
}