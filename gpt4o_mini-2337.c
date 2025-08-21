//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct {
    int weight;
    int value;
} Item;

typedef struct {
    int capacity;
    Item items[MAX];
    int itemCount;
} Knapsack;

double fractionalKnapsack(int capacity, Item items[], int itemCount) {
    double totalValue = 0.0;
    double ratio[MAX];

    // Calculate value to weight ratio
    for (int i = 0; i < itemCount; i++) {
        ratio[i] = (double)items[i].value / items[i].weight;
    }

    // Sort items based on value/weight ratio
    for (int i = 0; i < itemCount - 1; i++) {
        for (int j = 0; j < itemCount - i - 1; j++) {
            if (ratio[j] < ratio[j + 1]) {
                // Swap ratios
                double tempRatio = ratio[j];
                ratio[j] = ratio[j + 1];
                ratio[j + 1] = tempRatio;

                // Swap items
                Item tempItem = items[j];
                items[j] = items[j + 1];
                items[j + 1] = tempItem;
            }
        }
    }

    // Start adding items to the knapsack
    for (int i = 0; i < itemCount; i++) {
        if (capacity > 0 && items[i].weight > 0) {
            if (items[i].weight <= capacity) {
                totalValue += items[i].value;
                capacity -= items[i].weight;
            } else {
                totalValue += items[i].value * ((double)capacity / items[i].weight);
                capacity = 0; // knapsack is full
            }
        }
    }

    return totalValue;
}

int main() {
    Knapsack knapsack;
    knapsack.capacity = 50; // Example capacity
    knapsack.itemCount = 5;

    knapsack.items[0].weight = 10;
    knapsack.items[0].value = 60;

    knapsack.items[1].weight = 20;
    knapsack.items[1].value = 100;

    knapsack.items[2].weight = 30;
    knapsack.items[2].value = 120;

    knapsack.items[3].weight = 5;
    knapsack.items[3].value = 30;

    knapsack.items[4].weight = 8;
    knapsack.items[4].value = 40;

    printf("Total value for the knapsack: %.2f\n", 
           fractionalKnapsack(knapsack.capacity, knapsack.items, knapsack.itemCount));

    return 0;
}