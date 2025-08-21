//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_NAME_LENGTH 50

typedef struct item {
    char name[MAX_NAME_LENGTH];
    int quantity;
    int cost;
} item_t;

typedef struct {
    item_t items[MAX_ITEMS];
    int num_items;
} inventory_t;

void init_inventory(inventory_t* inv) {
    inv->num_items = 0;
}

void add_item(inventory_t* inv, const char* name, int quantity, int cost) {
    if (inv->num_items == MAX_ITEMS) {
        printf("Inventory is full!\n");
        return;
    }

    strcpy(inv->items[inv->num_items].name, name);
    inv->items[inv->num_items].quantity = quantity;
    inv->items[inv->num_items].cost = cost;
    inv->num_items++;
}

void remove_item(inventory_t* inv, const char* name) {
    for (int i = 0; i < inv->num_items; i++) {
        if (strcmp(inv->items[i].name, name) == 0) {
            for (int j = i; j < inv->num_items - 1; j++) {
                inv->items[j] = inv->items[j + 1];
            }
            inv->num_items--;
            return;
        }
    }
}

void print_inventory(inventory_t* inv) {
    printf("Inventory:\n");
    for (int i = 0; i < inv->num_items; i++) {
        printf("Item: %s\n", inv->items[i].name);
        printf("Quantity: %d\n", inv->items[i].quantity);
        printf("Cost: %d\n", inv->items[i].cost);
        printf("\n");
    }
}

int main() {
    inventory_t inv;
    init_inventory(&inv);

    add_item(&inv, "Apple", 10, 2);
    add_item(&inv, "Banana", 20, 1);
    add_item(&inv, "Orange", 30, 3);

    remove_item(&inv, "Apple");
    remove_item(&inv, "Banana");

    print_inventory(&inv);

    return 0;
}