//Gemma-7B DATASET v1.0 Category: Greedy Algorithms ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of items
#define MAX_ITEMS 10

// Define the maximum capacity of the knapsack
#define MAX_CAPACITY 20

// Define the item structure
typedef struct Item {
    int value;
    int weight;
} Item;

// Compare items by value per unit weight
int compareItems(Item a, Item b) {
    return a.value / a.weight - b.value / b.weight;
}

int main() {
    // Create an array of items
    Item items[MAX_ITEMS] = {
        {60, 10},
        {10, 20},
        {15, 30},
        {20, 40},
        {25, 50},
        {30, 60},
        {35, 70},
        {40, 80},
        {45, 90},
        {50, 100}
    };

    // Sort the items by value per unit weight
    qsort(items, MAX_ITEMS, sizeof(Item), compareItems);

    // Calculate the total weight and value
    int totalWeight = 0;
    int totalValue = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        totalWeight += items[i].weight;
        totalValue += items[i].value;
    }

    // Print the total weight and value
    printf("Total weight: %d\n", totalWeight);
    printf("Total value: %d\n", totalValue);

    return 0;
}