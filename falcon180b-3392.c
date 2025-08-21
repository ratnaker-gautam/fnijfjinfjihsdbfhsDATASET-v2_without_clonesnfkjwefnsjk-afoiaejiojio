//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_ITEMS 10
#define MAX_NAME_LENGTH 50
#define MAX_PRICE 10000

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} item;

typedef struct {
    item items[MAX_ITEMS];
    int num_items;
} inventory;

void initialize_inventory(inventory* inv) {
    inv->num_items = 0;
}

void add_item(inventory* inv, const char* name, float price) {
    if (inv->num_items >= MAX_ITEMS) {
        fprintf(stderr, "Error: Inventory is full.\n");
        return;
    }

    item new_item = {.name = name,.price = price};
    inv->items[inv->num_items] = new_item;
    inv->num_items++;
}

void remove_item(inventory* inv, const char* name) {
    for (int i = 0; i < inv->num_items; i++) {
        if (strcmp(inv->items[i].name, name) == 0) {
            inv->items[i] = inv->items[--inv->num_items];
            return;
        }
    }

    fprintf(stderr, "Error: Item not found.\n");
}

void print_inventory(const inventory* inv) {
    printf("Inventory:\n");
    for (int i = 0; i < inv->num_items; i++) {
        printf("%s - $%.2f\n", inv->items[i].name, inv->items[i].price);
    }
}

int main() {
    inventory inv;
    initialize_inventory(&inv);

    add_item(&inv, "Canned food", 1.50);
    add_item(&inv, "Bottled water", 0.75);
    add_item(&inv, "First aid kit", 10.00);
    add_item(&inv, "Ammunition", 2.50);
    add_item(&inv, "Fuel", 5.00);

    print_inventory(&inv);

    remove_item(&inv, "Canned food");
    remove_item(&inv, "Bottled water");

    print_inventory(&inv);

    return 0;
}