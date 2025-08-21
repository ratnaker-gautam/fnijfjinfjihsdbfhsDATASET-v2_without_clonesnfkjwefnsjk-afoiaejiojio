//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_ITEM_NAME_LENGTH 50
#define MAX_ITEM_QUANTITY 1000

typedef struct {
    char itemName[MAX_ITEM_NAME_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int numItems;
} Warehouse;

void initializeWarehouse(Warehouse* warehouse) {
    warehouse->numItems = 0;
}

int addItemToWarehouse(Warehouse* warehouse, const char* itemName, int quantity) {
    if (warehouse->numItems >= MAX_WAREHOUSE_SIZE) {
        return -1;
    }

    strncpy(warehouse->items[warehouse->numItems].itemName, itemName, MAX_ITEM_NAME_LENGTH);
    warehouse->items[warehouse->numItems].quantity = quantity;
    warehouse->numItems++;

    return 0;
}

int removeItemFromWarehouse(Warehouse* warehouse, const char* itemName) {
    for (int i = 0; i < warehouse->numItems; i++) {
        if (strcmp(warehouse->items[i].itemName, itemName) == 0) {
            warehouse->numItems--;
            for (int j = i; j < warehouse->numItems; j++) {
                warehouse->items[j] = warehouse->items[j+1];
            }
            return 0;
        }
    }

    return -1;
}

int updateItemQuantity(Warehouse* warehouse, const char* itemName, int quantity) {
    for (int i = 0; i < warehouse->numItems; i++) {
        if (strcmp(warehouse->items[i].itemName, itemName) == 0) {
            warehouse->items[i].quantity = quantity;
            return 0;
        }
    }

    return -1;
}

int getItemQuantity(Warehouse* warehouse, const char* itemName) {
    for (int i = 0; i < warehouse->numItems; i++) {
        if (strcmp(warehouse->items[i].itemName, itemName) == 0) {
            return warehouse->items[i].quantity;
        }
    }

    return -1;
}

void printWarehouseItems(Warehouse* warehouse) {
    printf("Warehouse Inventory:\n");
    for (int i = 0; i < warehouse->numItems; i++) {
        printf("%s: %d\n", warehouse->items[i].itemName, warehouse->items[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);

    addItemToWarehouse(&warehouse, "Apples", 100);
    addItemToWarehouse(&warehouse, "Oranges", 50);
    addItemToWarehouse(&warehouse, "Bananas", 25);

    printWarehouseItems(&warehouse);

    removeItemFromWarehouse(&warehouse, "Apples");

    printWarehouseItems(&warehouse);

    updateItemQuantity(&warehouse, "Oranges", 75);

    printWarehouseItems(&warehouse);

    int appleQuantity = getItemQuantity(&warehouse, "Apples");
    int orangeQuantity = getItemQuantity(&warehouse, "Oranges");

    printf("Apples: %d\nOranges: %d\n", appleQuantity, orangeQuantity);

    return 0;
}