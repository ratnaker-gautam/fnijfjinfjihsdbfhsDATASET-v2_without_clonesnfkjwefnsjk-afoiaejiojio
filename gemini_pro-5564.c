//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Item structure
typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

// Warehouse structure
typedef struct Warehouse {
    Item items[100];
    int num_items;
} Warehouse;

// Function to add an item to the warehouse
void add_item(Warehouse *warehouse, Item *item) {
    warehouse->items[warehouse->num_items] = *item;
    warehouse->num_items++;
}

// Function to remove an item from the warehouse
void remove_item(Warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            break;
        }
    }

    if (i < warehouse->num_items) {
        for (int j = i; j < warehouse->num_items - 1; j++) {
            warehouse->items[j] = warehouse->items[j + 1];
        }
        warehouse->num_items--;
    }
}

// Function to search for an item in the warehouse
Item* search_item(Warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            return &warehouse->items[i];
        }
    }

    return NULL;
}

// Function to print the warehouse inventory
void print_inventory(Warehouse *warehouse) {
    int i;
    printf("Warehouse Inventory:\n");
    printf("--------------------\n");
    for (i = 0; i < warehouse->num_items; i++) {
        printf("%s: %d units, $%.2f each\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

// Main function
int main() {
    // Create a new warehouse
    Warehouse warehouse;
    warehouse.num_items = 0;

    // Add some items to the warehouse
    Item item1 = {"Apple", 10, 0.50};
    add_item(&warehouse, &item1);

    Item item2 = {"Orange", 20, 0.75};
    add_item(&warehouse, &item2);

    Item item3 = {"Banana", 30, 1.00};
    add_item(&warehouse, &item3);

    // Print the warehouse inventory
    print_inventory(&warehouse);

    // Search for an item in the warehouse
    Item* item = search_item(&warehouse, "Banana");
    if (item != NULL) {
        printf("Found item: %s, %d units, $%.2f each\n", item->name, item->quantity, item->price);
    } else {
        printf("Item not found!\n");
    }

    // Remove an item from the warehouse
    remove_item(&warehouse, "Orange");

    // Print the warehouse inventory again
    print_inventory(&warehouse);

    return 0;
}