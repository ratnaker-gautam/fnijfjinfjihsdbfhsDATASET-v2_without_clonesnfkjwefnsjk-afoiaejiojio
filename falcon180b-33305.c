//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double price;
    int quantity;
} item_t;

void add_item(item_t *items, int num_items, char *name, double price, int quantity) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Too many items.\n");
        return;
    }

    strncpy(items[num_items].name, name, MAX_NAME_LENGTH);
    items[num_items].price = price;
    items[num_items].quantity = quantity;

    num_items++;
}

void remove_item(item_t *items, int num_items, int index) {
    if (index < 0 || index >= num_items) {
        printf("Error: Invalid item index.\n");
        return;
    }

    num_items--;

    if (index < num_items) {
        memmove(&items[index], &items[index+1], sizeof(item_t) * (num_items - index));
    }
}

void display_items(item_t *items, int num_items) {
    printf("Items:\n");

    for (int i = 0; i < num_items; i++) {
        printf("%s - $%.2f - %d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

void calculate_total_cost(item_t *items, int num_items) {
    double total_cost = 0.0;

    for (int i = 0; i < num_items; i++) {
        total_cost += items[i].price * items[i].quantity;
    }

    printf("Total cost: $%.2f\n", total_cost);
}

int main() {
    item_t items[MAX_ITEMS];
    int num_items = 0;

    add_item(items, num_items, "Ammunition", 1.50, 50);
    add_item(items, num_items, "Water", 3.00, 10);
    add_item(items, num_items, "Canned Food", 2.50, 20);

    display_items(items, num_items);

    remove_item(items, num_items, 1);

    display_items(items, num_items);

    calculate_total_cost(items, num_items);

    return 0;
}