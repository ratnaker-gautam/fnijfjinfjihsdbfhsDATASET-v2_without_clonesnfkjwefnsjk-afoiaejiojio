//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int total_items;
} Warehouse;

void initialize_warehouse(Warehouse *warehouse) {
    warehouse->total_items = 0;
}

void add_item(Warehouse *warehouse, const char *name, int quantity) {
    if (warehouse->total_items >= MAX_ITEMS) {
        printf("Warehouse is full! Cannot add more items.\n");
        return;
    }

    strcpy(warehouse->items[warehouse->total_items].name, name);
    warehouse->items[warehouse->total_items].quantity = quantity;
    warehouse->total_items++;
}

void remove_item(Warehouse *warehouse, const char *name) {
    for (int i = 0; i < warehouse->total_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->items[i] = warehouse->items[warehouse->total_items - 1];
            warehouse->total_items--;
            printf("Item '%s' removed from warehouse.\n", name);
            return;
        }
    }
    printf("Item '%s' not found in warehouse.\n", name);
}

void update_quantity(Warehouse *warehouse, const char *name, int quantity) {
    for (int i = 0; i < warehouse->total_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->items[i].quantity += quantity;
            printf("Item '%s' updated to quantity %d.\n", name, warehouse->items[i].quantity);
            return;
        }
    }
    printf("Item '%s' not found in warehouse.\n", name);
}

void display_warehouse(const Warehouse *warehouse) {
    printf("\nWarehouse Inventory:\n");
    for (int i = 0; i < warehouse->total_items; i++) {
        printf("Name: %s, Quantity: %d\n", warehouse->items[i].name, warehouse->items[i].quantity);
    }
    printf("\n");
}

int main() {
    Warehouse warehouse;
    initialize_warehouse(&warehouse);

    add_item(&warehouse, "Widget", 50);
    add_item(&warehouse, "Gadget", 30);
    add_item(&warehouse, "Thingamajig", 20);
    display_warehouse(&warehouse);

    update_quantity(&warehouse, "Widget", 10);
    remove_item(&warehouse, "Gadget");
    display_warehouse(&warehouse);

    update_quantity(&warehouse, "Nonexistent", 5);
    remove_item(&warehouse, "Nonexistent");

    printf("Final Inventory:\n");
    display_warehouse(&warehouse);

    return 0;
}