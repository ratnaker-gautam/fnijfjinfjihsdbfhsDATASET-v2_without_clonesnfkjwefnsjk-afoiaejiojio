//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_ITEM_NAME_LENGTH 50
#define MAX_ITEM_QUANTITY 1000

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int num_items;
} Warehouse;

void initializeWarehouse(Warehouse* warehouse) {
    warehouse->num_items = 0;
}

void addItem(Warehouse* warehouse, char* name, int quantity) {
    if (warehouse->num_items >= MAX_WAREHOUSE_SIZE) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    Item newItem;
    strcpy(newItem.name, name);
    newItem.quantity = quantity;

    warehouse->items[warehouse->num_items++] = newItem;
}

void removeItem(Warehouse* warehouse, char* name) {
    for (int i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->num_items--;

            for (int j = i; j < warehouse->num_items; j++) {
                warehouse->items[j] = warehouse->items[j + 1];
            }

            return;
        }
    }

    printf("Error: Item not found.\n");
}

void updateItemQuantity(Warehouse* warehouse, char* name, int quantity) {
    for (int i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void printWarehouseInventory(Warehouse* warehouse) {
    printf("Warehouse Inventory:\n");
    for (int i = 0; i < warehouse->num_items; i++) {
        printf("%s: %d\n", warehouse->items[i].name, warehouse->items[i].quantity);
    }
}

int main() {
    Warehouse myWarehouse;
    initializeWarehouse(&myWarehouse);

    addItem(&myWarehouse, "Apples", 100);
    addItem(&myWarehouse, "Oranges", 200);
    addItem(&myWarehouse, "Bananas", 300);

    printWarehouseInventory(&myWarehouse);

    updateItemQuantity(&myWarehouse, "Apples", 150);

    printWarehouseInventory(&myWarehouse);

    removeItem(&myWarehouse, "Bananas");

    printWarehouseInventory(&myWarehouse);

    return 0;
}