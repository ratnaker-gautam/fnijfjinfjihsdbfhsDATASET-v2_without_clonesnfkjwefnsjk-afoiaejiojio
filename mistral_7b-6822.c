//MISTRAL-7B DATASET v1.0 Category: Greedy Algorithms ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#define MAX_ITEMS 10
#define MAX_CAPACITY 50

typedef struct {
    int id;
    int weight;
    int value;
} Item;

Item items[MAX_ITEMS];
int capacity;

void print_items() {
    printf("Items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("Item %d: Weight %d, Value %d\n", items[i].id, items[i].weight, items[i].value);
    }
}

void fill_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].id = i + 1;
        items[i].weight = rand() % 51 + 1;
        items[i].value = rand() % 101 + 1;
    }
}

int main() {
    srand(time(NULL));
    fill_items();
    print_items();

    printf("\nCapacity: %d\n", &capacity);

    printf("\nGreedy Knapsack Algorithm:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (capacity >= items[i].weight) {
            capacity -= items[i].weight;
            printf("Added Item %d\n", items[i].id);
            printf("Current capacity: %d\n", capacity);
            printf("Current value: %d\n", items[i].value);
        } else {
            printf("Skipped Item %d due to capacity constraint\n", items[i].id);
            break;
        }
    }

    printf("\nFinal capacity: %d\n", capacity);

    return 0;
}