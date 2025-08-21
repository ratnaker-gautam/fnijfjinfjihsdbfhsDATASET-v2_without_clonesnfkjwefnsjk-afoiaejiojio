//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: portable
#include <stdio.h>
#include <stdlib.h>

// Structure to represent an item
struct Item {
    int value;
    int weight;
};

// Function to compare two items based on their value-to-weight ratio
int compare(const void *a, const void *b) {
    double ratio1 = (double)((struct Item *)a)->value / (double)((struct Item *)a)->weight;
    double ratio2 = (double)((struct Item *)b)->value / (double)((struct Item *)b)->weight;
    return (ratio2 - ratio1 > 0) - (ratio2 - ratio1 < 0); // Returns 1 if ratio1 < ratio2, -1 if ratio1 > ratio2, 0 otherwise
}

// Function to perform the activity selection problem using a greedy approach
double fractionalKnapsack(struct Item items[], int n, int capacity) {
    // Sort items by value-to-weight ratio in descending order
    qsort(items, n, sizeof(struct Item), compare);
    
    double totalValue = 0.0;
    for (int i = 0; i < n; i++) {
        if (capacity <= 0) {
            break; // No more capacity in the knapsack
        }
        
        if (items[i].weight <= capacity) {
            // Take the whole item
            totalValue += items[i].value;
            capacity -= items[i].weight;
        } else {
            // Take the fractional part of the item
            totalValue += items[i].value * ((double)capacity / items[i].weight);
            capacity = 0; // Knapsack is full
        }
    }
    
    return totalValue;
}

int main() {
    int n = 5; // Number of items
    struct Item items[] = {
        {60, 10}, // value = 60, weight = 10
        {100, 20}, // value = 100, weight = 20
        {120, 30}, // value = 120, weight = 30
        {90, 10}, // value = 90, weight = 10
        {45, 5}   // value = 45, weight = 5
    };
    
    int capacity = 50; // Maximum weight of knapsack

    double maxProfit = fractionalKnapsack(items, n, capacity);
    printf("Maximum profit in the knapsack: %.2f\n", maxProfit);

    return 0;
}