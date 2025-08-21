//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define NUM_ITEMS 10

typedef struct {
    int value;
    int weight;
} Item;

void generateItems(Item items[]) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        items[i].value = rand() % 100;
        items[i].weight = rand() % 50 + 1;
    }
}

int compare(const void* a, const void* b) {
    const Item* itemA = (const Item*)a;
    const Item* itemB = (const Item*)b;
    if (itemA->value / itemA->weight > itemB->value / itemB->weight) {
        return -1;
    } else if (itemA->value / itemA->weight < itemB->value / itemB->weight) {
        return 1;
    } else {
        return 0;
    }
}

void knapSack(Item items[], int n, int W) {
    qsort(items, n, sizeof(Item), compare);
    int i = 0, w = 0;
    while (i < n && w < W) {
        if (items[i].weight <= W) {
            w += items[i].weight;
            i++;
        } else {
            int j;
            for (j = 0; j < i; j++) {
                if (items[j].value / items[j].weight > items[i].value / items[i].weight) {
                    break;
                }
            }
            if (j == 0) {
                break;
            } else {
                i = j;
            }
        }
    }
    printf("Maximum value: %d\n", w);
}

int main() {
    Item items[NUM_ITEMS];
    generateItems(items);
    int W = rand() % 500 + 1;
    printf("Items:\n");
    for (int i = 0; i < NUM_ITEMS; i++) {
        printf("%d: Value = %d, Weight = %d\n", i + 1, items[i].value, items[i].weight);
    }
    printf("Capacity of the bag: %d\n", W);
    knapSack(items, NUM_ITEMS, W);
    return 0;
}