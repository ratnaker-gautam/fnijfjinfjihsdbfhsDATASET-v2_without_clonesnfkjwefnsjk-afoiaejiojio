//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ITEMS 100
#define NUM_SURVIVORS 10

typedef struct {
    int id;
    int value;
    int weight;
} item;

void generate_items(item items[]) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        items[i].id = i;
        items[i].value = rand() % 100;
        items[i].weight = rand() % 50;
    }
}

void print_items(item items[]) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        printf("Item %d: Value %d, Weight %d\n", items[i].id, items[i].value, items[i].weight);
    }
}

void sort_items(item items[]) {
    for (int i = 0; i < NUM_ITEMS - 1; i++) {
        for (int j = i + 1; j < NUM_ITEMS; j++) {
            if (items[j].value / items[j].weight > items[i].value / items[i].weight) {
                item temp = items[i];
                items[i] = items[j];
                items[j] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    item items[NUM_ITEMS];
    generate_items(items);
    printf("Unsorted items:\n");
    print_items(items);

    sort_items(items);
    printf("\nSorted items:\n");
    print_items(items);

    int knapsack_capacity = 200;
    int total_value = 0;

    for (int i = 0; i < NUM_SURVIVORS; i++) {
        int survivor_capacity = knapsack_capacity / NUM_SURVIVORS;
        int current_value = 0;

        for (int j = 0; j < NUM_ITEMS; j++) {
            if (items[j].weight <= survivor_capacity - current_value) {
                current_value += items[j].value;
                printf("Survivor %d picked up item %d\n", i + 1, j + 1);
            }
        }

        total_value += current_value;
    }

    printf("\nTotal value collected: %d\n", total_value);

    return 0;
}