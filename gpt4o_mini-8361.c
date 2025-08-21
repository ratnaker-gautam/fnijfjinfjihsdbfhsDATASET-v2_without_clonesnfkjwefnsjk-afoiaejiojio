//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ITEMS 100
#define ITEM_NAME_LENGTH 30

typedef struct {
    char name[ITEM_NAME_LENGTH];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
} Warehouse;

void initializeWarehouse(Warehouse *warehouse) {
    warehouse->count = 0;
}

bool addItem(Warehouse *warehouse, char *name, int quantity, float price) {
    if (warehouse->count >= MAX_ITEMS) {
        printf("Warehouse is full! Cannot add more items.\n");
        return false;
    }
    strcpy(warehouse->items[warehouse->count].name, name);
    warehouse->items[warehouse->count].quantity = quantity;
    warehouse->items[warehouse->count].price = price;
    warehouse->count++;
    printf("Added %s to warehouse.\n", name);
    return true;
}

bool removeItem(Warehouse *warehouse, char *name) {
    for (int i = 0; i < warehouse->count; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            printf("Removed %s from warehouse.\n", name);
            warehouse->items[i] = warehouse->items[warehouse->count - 1]; // Swap and reduce count
            warehouse->count--;
            return true;
        }
    }
    printf("Item %s not found in warehouse.\n", name);
    return false;
}

void displayItems(const Warehouse *warehouse) {
    printf("Current items in warehouse:\n");
    for (int i = 0; i < warehouse->count; i++) {
        printf("%d. %s - Quantity: %d, Price: %.2f\n", i + 1, warehouse->items[i].name,
               warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

void searchItem(const Warehouse *warehouse, char *name) {
    for (int i = 0; i < warehouse->count; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            printf("Item found: %s - Quantity: %d, Price: %.2f\n", name,
                   warehouse->items[i].quantity,
                   warehouse->items[i].price);
            return;
        }
    }
    printf("Item %s not found in warehouse.\n", name);
}

void updateItem(Warehouse *warehouse, char *name, int quantity, float price) {
    for (int i = 0; i < warehouse->count; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->items[i].quantity = quantity;
            warehouse->items[i].price = price;
            printf("Updated %s: New Quantity: %d, New Price: %.2f\n", name, quantity, price);
            return;
        }
    }
    printf("Item %s not found for update in warehouse.\n", name);
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);

    addItem(&warehouse, "Widgets", 100, 1.99);
    addItem(&warehouse, "Gadgets", 50, 2.99);
    displayItems(&warehouse);

    searchItem(&warehouse, "Widgets");
    updateItem(&warehouse, "Widgets", 120, 1.89);
    displayItems(&warehouse);

    removeItem(&warehouse, "Gadgets");
    displayItems(&warehouse);

    removeItem(&warehouse, "NonexistentItem");

    return 0;
}