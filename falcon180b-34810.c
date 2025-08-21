//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUM_COINS 1000
#define MAX_NUM_ITEMS 1000

typedef struct {
    int value;
    int weight;
} Item;

void generateItems(Item items[], int numItems) {
    for (int i = 0; i < numItems; i++) {
        items[i].value = rand() % 1000;
        items[i].weight = rand() % 100;
    }
}

int compareItems(const void *a, const void *b) {
    Item itemA = *((Item *) a);
    Item itemB = *((Item *) b);

    if (itemA.value > itemB.value) {
        return -1;
    } else if (itemA.value == itemB.value) {
        if (itemA.weight > itemB.weight) {
            return -1;
        } else if (itemA.weight == itemB.weight) {
            return 0;
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}

int knapSack(Item items[], int numItems, int capacity) {
    qsort(items, numItems, sizeof(Item), compareItems);

    int value = 0;
    for (int i = 0; i < numItems; i++) {
        if (capacity >= items[i].weight) {
            value += items[i].value;
            capacity -= items[i].weight;
        } else {
            int remainingCapacity = capacity;
            int j;
            for (j = i - 1; j >= 0 && items[j].weight > remainingCapacity; j--) {
                remainingCapacity -= items[j].weight;
            }

            if (j >= 0) {
                value += items[j].value;
                capacity = remainingCapacity;
            } else {
                break;
            }
        }
    }

    return value;
}

int main() {
    srand(time(NULL));

    int numItems = rand() % MAX_NUM_ITEMS + 1;
    Item items[MAX_NUM_ITEMS];
    generateItems(items, numItems);

    int capacity = rand() % MAX_NUM_COINS + 1;

    int value = knapSack(items, numItems, capacity);

    printf("Value of items in knapsack: %d\n", value);

    return 0;
}