//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int itemCount;
} Warehouse;

void initializeWarehouse(Warehouse *warehouse) {
    warehouse->itemCount = 0;
    printf("Warehouse initialized successfully.\n");
}

void addItem(Warehouse *warehouse, char *name, int quantity, float price) {
    if (warehouse->itemCount < MAX_ITEMS) {
        Item newItem;
        strcpy(newItem.name, name);
        newItem.quantity = quantity;
        newItem.price = price;
        warehouse->items[warehouse->itemCount++] = newItem;
        printf("Item '%s' added successfully.\n", newItem.name);
    } else {
        printf("Cannot add item: Warehouse is full.\n");
    }
}

void removeItem(Warehouse *warehouse, char *name) {
    for (int i = 0; i < warehouse->itemCount; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            for (int j = i; j < warehouse->itemCount - 1; j++) {
                warehouse->items[j] = warehouse->items[j + 1];
            }
            warehouse->itemCount--;
            printf("Item '%s' removed successfully.\n", name);
            return;
        }
    }
    printf("Item '%s' not found in warehouse.\n", name);
}

void updateItemQuantity(Warehouse *warehouse, char *name, int quantity) {
    for (int i = 0; i < warehouse->itemCount; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->items[i].quantity += quantity;
            printf("Item '%s' quantity updated to %d.\n", name, warehouse->items[i].quantity);
            return;
        }
    }
    printf("Item '%s' not found to update quantity.\n", name);
}

void displayItems(const Warehouse *warehouse) {
    printf("Current items in warehouse:\n");
    for (int i = 0; i < warehouse->itemCount; i++) {
        printf("  %s: Quantity: %d, Price: %.2f\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

float getTotalValue(const Warehouse *warehouse) {
    float totalValue = 0.0;
    for (int i = 0; i < warehouse->itemCount; i++) {
        totalValue += warehouse->items[i].quantity * warehouse->items[i].price;
    }
    return totalValue;
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);
    
    addItem(&warehouse, "Widget A", 10, 2.50);
    addItem(&warehouse, "Gadget B", 5, 4.75);
    addItem(&warehouse, "Widget C", 20, 1.50);

    displayItems(&warehouse);
    
    printf("Total warehouse value: %.2f\n", getTotalValue(&warehouse));
    
    updateItemQuantity(&warehouse, "Widget A", 5);
    removeItem(&warehouse, "Gadget B");
    
    displayItems(&warehouse);
    printf("Total warehouse value after updates: %.2f\n", getTotalValue(&warehouse));

    return 0;
}