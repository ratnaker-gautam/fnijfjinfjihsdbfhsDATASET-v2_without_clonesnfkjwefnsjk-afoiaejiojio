//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define ITEM_NAME_LEN 30

typedef struct {
    char name[ITEM_NAME_LEN];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
} Warehouse;

void initializeWarehouse(Warehouse *warehouse) {
    warehouse->count = 0;
}

void addItem(Warehouse *warehouse, const char *itemName, int quantity) {
    if (warehouse->count < MAX_ITEMS) {
        strcpy(warehouse->items[warehouse->count].name, itemName);
        warehouse->items[warehouse->count].quantity = quantity;
        warehouse->count++;
        printf("Added: %s, Quantity: %d\n", itemName, quantity);
    } else {
        printf("Warehouse is full. Cannot add more items.\n");
    }
}

void removeItem(Warehouse *warehouse, const char *itemName) {
    for (int i = 0; i < warehouse->count; i++) {
        if (strcmp(warehouse->items[i].name, itemName) == 0) {
            printf("Removed: %s, Quantity: %d\n", warehouse->items[i].name, warehouse->items[i].quantity);
            warehouse->items[i] = warehouse->items[warehouse->count - 1];
            warehouse->count--;
            return;
        }
    }
    printf("Item not found in warehouse: %s\n", itemName);
}

void updateQuantity(Warehouse *warehouse, const char *itemName, int quantity) {
    for (int i = 0; i < warehouse->count; i++) {
        if (strcmp(warehouse->items[i].name, itemName) == 0) {
            warehouse->items[i].quantity += quantity;
            printf("Updated: %s, New Quantity: %d\n", itemName, warehouse->items[i].quantity);
            return;
        }
    }
    printf("Item not found in warehouse: %s\n", itemName);
}

void printInventory(Warehouse *warehouse) {
    printf("\nCurrent Inventory:\n");
    for (int i = 0; i < warehouse->count; i++) {
        printf("Item: %s, Quantity: %d\n", warehouse->items[i].name, warehouse->items[i].quantity);
    }
    printf("\n");
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);
    
    addItem(&warehouse, "Apples", 50);
    addItem(&warehouse, "Oranges", 30);
    
    printInventory(&warehouse);
    
    updateQuantity(&warehouse, "Oranges", 20);
    printInventory(&warehouse);
    
    removeItem(&warehouse, "Apples");
    printInventory(&warehouse);
    
    updateQuantity(&warehouse, "Bananas", 10); // Item not found scenario
    removeItem(&warehouse, "Grapes"); // Item not found scenario

    return 0;
}