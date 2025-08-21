//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int value;
    int weight;
} Item;

int compare_value_to_weight(const void* a, const void* b) {
    const Item* item1 = a;
    const Item* item2 = b;

    if (item1->value / item1->weight > item2->value / item2->weight) {
        return 1;
    } else if (item1->value / item1->weight < item2->value / item2->weight) {
        return -1;
    } else {
        return 0;
    }
}

void greedy_algorithm(Item items[], int n, int capacity) {
    qsort(items, n, sizeof(Item), compare_value_to_weight);

    int current_capacity = 0;

    for (int i = 0; i < n; i++) {
        if (current_capacity + items[i].weight <= capacity) {
            current_capacity += items[i].weight;
        }
    }

    printf("Total value: %d\n", current_capacity);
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

    greedy_algorithm(items, n, capacity);

    return 0;
}