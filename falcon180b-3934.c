//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_ITEM_NAME_LENGTH 50
#define MAX_ITEM_QUANTITY 100

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int size;
} Warehouse;

void initializeWarehouse(Warehouse* warehouse) {
    for (int i = 0; i < MAX_WAREHOUSE_SIZE; i++) {
        warehouse->items[i].quantity = 0;
    }
    warehouse->size = 0;
}

void addItem(Warehouse* warehouse, char* itemName, int itemQuantity) {
    for (int i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->items[i].name, itemName) == 0) {
            warehouse->items[i].quantity += itemQuantity;
            return;
        }
    }
    strcpy(warehouse->items[warehouse->size].name, itemName);
    warehouse->items[warehouse->size].quantity = itemQuantity;
    warehouse->size++;
}

void removeItem(Warehouse* warehouse, char* itemName, int itemQuantity) {
    for (int i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->items[i].name, itemName) == 0) {
            if (warehouse->items[i].quantity >= itemQuantity) {
                warehouse->items[i].quantity -= itemQuantity;
            } else {
                printf("Not enough %s in warehouse.\n", itemName);
            }
            return;
        }
    }
    printf("No %s in warehouse.\n", itemName);
}

void displayWarehouse(Warehouse* warehouse) {
    printf("Warehouse inventory:\n");
    for (int i = 0; i < warehouse->size; i++) {
        printf("%s: %d\n", warehouse->items[i].name, warehouse->items[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);

    addItem(&warehouse, "Apples", 1000);
    addItem(&warehouse, "Oranges", 500);
    addItem(&warehouse, "Bananas", 200);

    displayWarehouse(&warehouse);

    removeItem(&warehouse, "Apples", 200);
    removeItem(&warehouse, "Bananas", 100);

    displayWarehouse(&warehouse);

    return 0;
}