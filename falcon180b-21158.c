//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_NAME_LEN 100
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
} Item;

void add_item(Item *inventory, int num_items, char *name, int quantity) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: inventory is full.\n");
        return;
    }

    strncpy(inventory[num_items].name, name, MAX_NAME_LEN);
    inventory[num_items].quantity = quantity;
    num_items++;
}

void remove_item(Item *inventory, int num_items, char *name) {
    int i;

    for (i = 0; i < num_items; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = 0;
            return;
        }
    }

    printf("Error: item not found.\n");
}

void display_inventory(Item *inventory, int num_items) {
    int i;

    for (i = 0; i < num_items; i++) {
        if (inventory[i].quantity > 0) {
            printf("%s: %d\n", inventory[i].name, inventory[i].quantity);
        }
    }
}

int main() {
    Item inventory[MAX_ITEMS];
    int num_items = 0;

    add_item(inventory, num_items, "Widget", 100);
    add_item(inventory, num_items, "Gizmo", 50);
    add_item(inventory, num_items, "Doodad", 25);

    display_inventory(inventory, num_items);

    remove_item(inventory, num_items, "Widget");

    display_inventory(inventory, num_items);

    return 0;
}