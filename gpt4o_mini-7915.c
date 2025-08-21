//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: calm
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int weight;
    float value;
    float valuePerWeight;
} Item;

int compare(const void* a, const void* b) {
    Item* item1 = (Item*)a;
    Item* item2 = (Item*)b;
    return (item1->valuePerWeight < item2->valuePerWeight) - (item1->valuePerWeight > item2->valuePerWeight);
}

void calculateMaxValue(Item* items, int itemCount, int capacity) {
    qsort(items, itemCount, sizeof(Item), compare);
    
    float totalValue = 0.0;
    int currentWeight = 0;

    printf("Selected items (Weight, Value):\n");

    for (int i = 0; i < itemCount; i++) {
        if (currentWeight + items[i].weight <= capacity) {
            currentWeight += items[i].weight;
            totalValue += items[i].value;
            printf("Item %d: (%d, %.2f)\n", i + 1, items[i].weight, items[i].value);
        } else {
            int remainingWeight = capacity - currentWeight;
            if (remainingWeight > 0) {
                float valueFraction = (items[i].valuePerWeight * remainingWeight);
                totalValue += valueFraction;
                printf("Item %d (partial): (%d, %.2f)\n", i + 1, remainingWeight, valueFraction);
            }
            break;
        }
    }

    printf("Total value collected: %.2f\n", totalValue);
}

int main() {
    int itemCount = 5;
    int capacity = 10;

    Item items[] = {
        {2, 10, 0}, // Initialized valuePerWeight later
        {3, 15, 0}, // Initialized valuePerWeight later
        {5, 25, 0}, // Initialized valuePerWeight later
        {7, 7, 0},  // Initialized valuePerWeight later
        {1, 4, 0}   // Initialized valuePerWeight later
    };

    // Calculate value per weight for each item
    for (int i = 0; i < itemCount; i++) {
        items[i].valuePerWeight = items[i].value / items[i].weight;
    }

    printf("Capacity of the knapsack: %d\n", capacity);
    calculateMaxValue(items, itemCount, capacity);

    return 0;
}