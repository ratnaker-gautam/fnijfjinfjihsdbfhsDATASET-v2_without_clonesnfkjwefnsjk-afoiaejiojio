//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: enthusiastic
// Warehouse Management System Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 32

// Item structure
typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
} Item;

// Warehouse structure
typedef struct {
    int num_items;
    Item items[MAX_ITEMS];
} Warehouse;

// Function prototypes
void init_warehouse(Warehouse* warehouse);
void add_item(Warehouse* warehouse, const char* name, int quantity);
void remove_item(Warehouse* warehouse, const char* name);
void print_inventory(Warehouse* warehouse);

// Implementation
void init_warehouse(Warehouse* warehouse) {
    warehouse->num_items = 0;
}

void add_item(Warehouse* warehouse, const char* name, int quantity) {
    // Check if the warehouse is full
    if (warehouse->num_items >= MAX_ITEMS) {
        printf("Warehouse is full.\n");
        return;
    }

    // Add the item to the warehouse
    Item* item = &warehouse->items[warehouse->num_items];
    strcpy(item->name, name);
    item->quantity = quantity;
    warehouse->num_items++;
}

void remove_item(Warehouse* warehouse, const char* name) {
    // Check if the item is in the warehouse
    int i;
    for (i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            break;
        }
    }

    // Remove the item from the warehouse
    if (i < warehouse->num_items) {
        warehouse->num_items--;
        for (; i < warehouse->num_items; i++) {
            warehouse->items[i] = warehouse->items[i + 1];
        }
    } else {
        printf("Item not found in warehouse.\n");
    }
}

void print_inventory(Warehouse* warehouse) {
    // Print the inventory
    printf("Inventory:\n");
    for (int i = 0; i < warehouse->num_items; i++) {
        printf("%s: %d\n", warehouse->items[i].name, warehouse->items[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);

    // Add some items to the warehouse
    add_item(&warehouse, "Apples", 10);
    add_item(&warehouse, "Bananas", 20);
    add_item(&warehouse, "Oranges", 30);

    // Remove an item from the warehouse
    remove_item(&warehouse, "Bananas");

    // Print the inventory
    print_inventory(&warehouse);

    return 0;
}