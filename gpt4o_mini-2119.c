//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define ITEM_NAME_LENGTH 50

typedef struct {
    char name[ITEM_NAME_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int itemCount;
} Warehouse;

void initializeWarehouse(Warehouse *warehouse) {
    warehouse->itemCount = 0;
}

int addItem(Warehouse *warehouse, const char *name, int quantity) {
    if (warehouse->itemCount >= MAX_ITEMS) {
        return -1; // Warehouse full
    }
    strcpy(warehouse->items[warehouse->itemCount].name, name);
    warehouse->items[warehouse->itemCount].quantity = quantity;
    warehouse->itemCount++;
    return 0; // Success
}

int removeItem(Warehouse *warehouse, const char *name) {
    for (int i = 0; i < warehouse->itemCount; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->itemCount--;
            for (int j = i; j < warehouse->itemCount; j++) {
                warehouse->items[j] = warehouse->items[j + 1];
            }
            return 0; // Success
        }
    }
    return -1; // Item not found
}

int updateItemQuantity(Warehouse *warehouse, const char *name, int quantity) {
    for (int i = 0; i < warehouse->itemCount; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->items[i].quantity = quantity;
            return 0; // Success
        }
    }
    return -1; // Item not found
}

void printWarehouse(const Warehouse *warehouse) {
    printf("Warehouse Inventory:\n");
    for (int i = 0; i < warehouse->itemCount; i++) {
        printf("Item: %s | Quantity: %d\n", warehouse->items[i].name, warehouse->items[i].quantity);
    }
}

void calculateTotalItems(const Warehouse *warehouse) {
    int total = 0;
    for (int i = 0; i < warehouse->itemCount; i++) {
        total += warehouse->items[i].quantity;
    }
    printf("Total Items in Warehouse: %d\n", total);
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);
    
    addItem(&warehouse, "Apples", 100);
    addItem(&warehouse, "Bananas", 150);
    addItem(&warehouse, "Oranges", 200);

    printWarehouse(&warehouse);
    calculateTotalItems(&warehouse);
    
    updateItemQuantity(&warehouse, "Apples", 120);
    printf("\nAfter updating Apples quantity:\n");
    printWarehouse(&warehouse);
    
    removeItem(&warehouse, "Bananas");
    printf("\nAfter removing Bananas:\n");
    printWarehouse(&warehouse);
    
    calculateTotalItems(&warehouse);
    
    return 0;
}