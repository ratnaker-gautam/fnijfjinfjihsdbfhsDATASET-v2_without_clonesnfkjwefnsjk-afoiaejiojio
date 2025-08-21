//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float cost;
} item_t;

void add_item(item_t *items, int num_items, char *name, float cost) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Too many items!\n");
        exit(1);
    }

    strcpy(items[num_items].name, name);
    items[num_items].cost = cost;
    num_items++;
}

void print_items(item_t *items, int num_items) {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s: $%.2f\n", items[i].name, items[i].cost);
    }
}

void calculate_total_cost(item_t *items, int num_items) {
    float total_cost = 0.0;

    for (int i = 0; i < num_items; i++) {
        total_cost += items[i].cost;
    }

    printf("Total cost: $%.2f\n", total_cost);
}

int main() {
    item_t items[MAX_ITEMS];
    int num_items = 0;

    add_item(items, num_items, "Laptop", 1000.00);
    add_item(items, num_items, "Monitor", 200.00);
    add_item(items, num_items, "Keyboard", 50.00);

    print_items(items, num_items);
    calculate_total_cost(items, num_items);

    return 0;
}