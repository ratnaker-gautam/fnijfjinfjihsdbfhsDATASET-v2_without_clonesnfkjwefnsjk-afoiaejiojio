//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
} Item;

typedef struct Inventory {
    Item items[MAX_ITEMS];
    int size;
} Inventory;

void add_item(Inventory* inventory, const char* name, int quantity) {
    if (inventory->size == MAX_ITEMS) {
        printf("Inventory is full. Cannot add more items.\n");
        return;
    }

    Item item;
    strcpy(item.name, name);
    item.quantity = quantity;
    inventory->items[inventory->size] = item;
    inventory->size++;
}

void remove_item(Inventory* inventory, const char* name) {
    for (int i = 0; i < inventory->size; i++) {
        if (strcmp(inventory->items[i].name, name) == 0) {
            inventory->size--;
            for (int j = i; j < inventory->size; j++) {
                inventory->items[j] = inventory->items[j + 1];
            }
            return;
        }
    }
    printf("Item not found in inventory.\n");
}

void update_quantity(Inventory* inventory, const char* name, int quantity) {
    for (int i = 0; i < inventory->size; i++) {
        if (strcmp(inventory->items[i].name, name) == 0) {
            inventory->items[i].quantity = quantity;
            return;
        }
    }
    printf("Item not found in inventory.\n");
}

void print_inventory(Inventory* inventory) {
    printf("Inventory:\n");
    for (int i = 0; i < inventory->size; i++) {
        printf("  Item: %s, Quantity: %d\n", inventory->items[i].name, inventory->items[i].quantity);
    }
}

int main() {
    Inventory inventory;
    inventory.size = 0;

    add_item(&inventory, "Apple", 10);
    add_item(&inventory, "Banana", 5);
    add_item(&inventory, "Orange", 15);

    print_inventory(&inventory);

    remove_item(&inventory, "Orange");
    print_inventory(&inventory);

    update_quantity(&inventory, "Banana", 8);
    print_inventory(&inventory);

    return 0;
}