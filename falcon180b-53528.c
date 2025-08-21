//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_COINS 5
#define MAX_ITEMS 5

typedef struct {
    char name[20];
    int value;
    int weight;
} Item;

typedef struct {
    int totalValue;
    int totalWeight;
} Knapsack;

void generateItems(Item items[], int numItems) {
    srand(time(NULL));

    for (int i = 0; i < numItems; i++) {
        sprintf(items[i].name, "Item %d", i+1);
        items[i].value = rand() % 100 + 1;
        items[i].weight = rand() % 20 + 1;
    }
}

int compareItems(const void* a, const void* b) {
    const Item* itemA = (const Item*)a;
    const Item* itemB = (const Item*)b;

    if (itemA->value > itemB->value) {
        return -1;
    } else if (itemA->value < itemB->value) {
        return 1;
    } else {
        return 0;
    }
}

void printItems(Item items[], int numItems) {
    for (int i = 0; i < numItems; i++) {
        printf("%s - Value: %d, Weight: %d\n", items[i].name, items[i].value, items[i].weight);
    }
}

void greedyKnapsack(Item items[], int numItems, int capacity, Knapsack* result) {
    qsort(items, numItems, sizeof(Item), compareItems);

    int currentWeight = 0;
    int currentValue = 0;

    for (int i = 0; i < numItems; i++) {
        if (currentWeight + items[i].weight <= capacity) {
            currentWeight += items[i].weight;
            currentValue += items[i].value;
        } else {
            break;
        }
    }

    result->totalValue = currentValue;
    result->totalWeight = currentWeight;
}

int main() {
    Item items[MAX_ITEMS];
    Knapsack result;

    generateItems(items, MAX_ITEMS);

    printf("Unsorted Items:\n");
    printItems(items, MAX_ITEMS);

    greedyKnapsack(items, MAX_ITEMS, 50, &result);

    printf("\nSorted Items by Value/Weight Ratio:\n");
    printItems(items, MAX_ITEMS);

    printf("\nKnapsack Contents:\n");
    printf("Total Value: %d\n", result.totalValue);
    printf("Total Weight: %d\n", result.totalWeight);

    return 0;
}