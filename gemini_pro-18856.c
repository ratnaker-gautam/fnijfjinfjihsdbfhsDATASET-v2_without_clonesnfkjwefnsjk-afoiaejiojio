//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_ITEMS 100
#define MAX_WEIGHT 100

struct Item {
    int weight;
    int value;
};

struct Knapsack {
    int capacity;
    struct Item items[MAX_ITEMS];
    int num_items;
};

void print_item(struct Item item) {
    printf("Item: weight=%d, value=%d\n", item.weight, item.value);
}

void print_knapsack(struct Knapsack knapsack) {
    printf("Knapsack: capacity=%d\n", knapsack.capacity);
    for (int i = 0; i < knapsack.num_items; i++) {
        print_item(knapsack.items[i]);
    }
}

bool cmp_item(struct Item a, struct Item b) {
    return (double)a.value / a.weight > (double)b.value / b.weight;
}

void sort_items(struct Knapsack *knapsack) {
    qsort(knapsack->items, knapsack->num_items, sizeof(struct Item), cmp_item);
}

int greedy_knapsack(struct Knapsack *knapsack) {
    int total_value = 0;
    int weight_remaining = knapsack->capacity;

    sort_items(knapsack);

    for (int i = 0; i < knapsack->num_items; i++) {
        struct Item item = knapsack->items[i];

        if (item.weight <= weight_remaining) {
            total_value += item.value;
            weight_remaining -= item.weight;
        } else {
            double fraction = (double)weight_remaining / item.weight;
            total_value += fraction * item.value;
            break;
        }
    }

    return total_value;
}

int main() {
    srand(time(NULL));

    struct Knapsack knapsack;

    knapsack.capacity = rand() % MAX_WEIGHT + 1;
    knapsack.num_items = rand() % MAX_ITEMS + 1;

    for (int i = 0; i < knapsack.num_items; i++) {
        knapsack.items[i].weight = rand() % MAX_WEIGHT + 1;
        knapsack.items[i].value = rand() % MAX_WEIGHT + 1;
    }

    print_knapsack(knapsack);

    int total_value = greedy_knapsack(&knapsack);

    printf("Total value: %d\n", total_value);

    return 0;
}