//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    int itemId;
    char itemName[MAX_NAME_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int itemCount;
} Warehouse;

void initializeWarehouse(Warehouse *warehouse) {
    warehouse->itemCount = 0;
}

void addItem(Warehouse *warehouse, int id, const char *name, int quantity) {
    if (warehouse->itemCount >= MAX_ITEMS) {
        printf("Warehouse is full! Cannot add more items.\n");
        return;
    }
    warehouse->items[warehouse->itemCount].itemId = id;
    strncpy(warehouse->items[warehouse->itemCount].itemName, name, MAX_NAME_LENGTH);
    warehouse->items[warehouse->itemCount].quantity = quantity;
    warehouse->itemCount++;
    printf("Added item: %s (ID: %d, Quantity: %d)\n", name, id, quantity);
}

void removeItem(Warehouse *warehouse, int id) {
    for (int i = 0; i < warehouse->itemCount; i++) {
        if (warehouse->items[i].itemId == id) {
            printf("Removing item: %s (ID: %d)\n", warehouse->items[i].itemName, id);
            for (int j = i; j < warehouse->itemCount - 1; j++) {
                warehouse->items[j] = warehouse->items[j + 1];
            }
            warehouse->itemCount--;
            return;
        }
    }
    printf("Item with ID %d not found!\n", id);
}

void displayItems(Warehouse *warehouse) {
    printf("\nCurrent items in warehouse:\n");
    for (int i = 0; i < warehouse->itemCount; i++) {
        printf("ID: %d | Name: %s | Quantity: %d\n",
               warehouse->items[i].itemId,
               warehouse->items[i].itemName,
               warehouse->items[i].quantity);
    }
    if (warehouse->itemCount == 0) {
        printf("No items in the warehouse.\n");
    }
}

void updateQuantity(Warehouse *warehouse, int id, int newQuantity) {
    for (int i = 0; i < warehouse->itemCount; i++) {
        if (warehouse->items[i].itemId == id) {
            warehouse->items[i].quantity = newQuantity;
            printf("Updated quantity for item: %s (ID: %d) to %d\n",
                   warehouse->items[i].itemName, id, newQuantity);
            return;
        }
    }
    printf("Item with ID %d not found! Cannot update quantity.\n", id);
}

void searchItem(Warehouse *warehouse, int id) {
    for (int i = 0; i < warehouse->itemCount; i++) {
        if (warehouse->items[i].itemId == id) {
            printf("Item found: %s (ID: %d, Quantity: %d)\n",
                   warehouse->items[i].itemName, id, warehouse->items[i].quantity);
            return;
        }
    }
    printf("Item with ID %d not found!\n", id);
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);
    
    // Simulating warehouse operations
    addItem(&warehouse, 1, "Apples", 100);
    addItem(&warehouse, 2, "Bananas", 200);
    addItem(&warehouse, 3, "Oranges", 150);
    
    displayItems(&warehouse);
    
    updateQuantity(&warehouse, 1, 120);
    searchItem(&warehouse, 2);
    
    removeItem(&warehouse, 3);
    displayItems(&warehouse);

    return 0;
}