//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: surrealist
/*
 * Surrealist Warehouse Management System
 *
 * A warehouse management system that takes inspiration from the surrealist movement.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Structures for items and warehouse
typedef struct {
    int id;
    char *name;
    int quantity;
    int location;
} Item;

typedef struct {
    int id;
    char *name;
    Item *items[100];
    int num_items;
} Warehouse;

// Function prototypes
void print_warehouse(Warehouse *warehouse);
void add_item(Warehouse *warehouse, Item *item);
void remove_item(Warehouse *warehouse, int item_id);
void update_item_quantity(Warehouse *warehouse, int item_id, int quantity);
void print_item(Item *item);

// Main function
int main() {
    srand(time(NULL));

    // Create a warehouse
    Warehouse warehouse = {
        .id = 1,
        .name = "Surrealist Warehouse",
        .num_items = 0
    };

    // Add some items to the warehouse
    Item item1 = {
        .id = 1,
        .name = "Chair",
        .quantity = 10,
        .location = 1
    };
    Item item2 = {
        .id = 2,
        .name = "Table",
        .quantity = 5,
        .location = 2
    };
    Item item3 = {
        .id = 3,
        .name = "Sofa",
        .quantity = 3,
        .location = 3
    };

    add_item(&warehouse, &item1);
    add_item(&warehouse, &item2);
    add_item(&warehouse, &item3);

    // Print the warehouse
    print_warehouse(&warehouse);

    // Update the quantity of an item
    update_item_quantity(&warehouse, 2, 7);

    // Remove an item
    remove_item(&warehouse, 3);

    // Print the warehouse again
    print_warehouse(&warehouse);

    return 0;
}

// Function definitions
void print_warehouse(Warehouse *warehouse) {
    printf("Warehouse: %s\n", warehouse->name);
    for (int i = 0; i < warehouse->num_items; i++) {
        Item *item = warehouse->items[i];
        printf("\tItem %d: %s (%d)\n", item->id, item->name, item->quantity);
    }
}

void add_item(Warehouse *warehouse, Item *item) {
    warehouse->items[warehouse->num_items] = item;
    warehouse->num_items++;
}

void remove_item(Warehouse *warehouse, int item_id) {
    for (int i = 0; i < warehouse->num_items; i++) {
        Item *item = warehouse->items[i];
        if (item->id == item_id) {
            // Remove the item from the array
            warehouse->items[i] = warehouse->items[warehouse->num_items - 1];
            warehouse->num_items--;
            break;
        }
    }
}

void update_item_quantity(Warehouse *warehouse, int item_id, int quantity) {
    for (int i = 0; i < warehouse->num_items; i++) {
        Item *item = warehouse->items[i];
        if (item->id == item_id) {
            item->quantity = quantity;
            break;
        }
    }
}

void print_item(Item *item) {
    printf("Item: %s (%d)\n", item->name, item->quantity);
}