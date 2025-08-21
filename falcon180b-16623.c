//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    int value;
    int weight;
} Item;

int compare(const void* a, const void* b) {
    const Item* itemA = (const Item*)a;
    const Item* itemB = (const Item*)b;

    if (itemA->value * itemB->weight > itemB->value * itemA->weight) {
        return 1;
    } else if (itemA->value * itemB->weight < itemB->value * itemA->weight) {
        return -1;
    } else {
        return 0;
    }
}

int knapsack(Item items[], int n, int capacity) {
    qsort(items, n, sizeof(Item), compare);

    int value = 0;
    int weight = 0;

    for (int i = 0; i < n; i++) {
        if (weight + items[i].weight <= capacity) {
            value += items[i].value;
            weight += items[i].weight;
        }
    }

    return value;
}

int main() {
    Item items[] = {
        {1, 1},
        {2, 2},
        {3, 3},
        {4, 4},
        {5, 5}
    };

    int n = sizeof(items) / sizeof(Item);
    int capacity = 10;

    int value = knapsack(items, n, capacity);

    printf("Value: %d\n", value);

    return 0;
}