//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: post-apocalyptic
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
    int numItems;
} Warehouse;

void initWarehouse(Warehouse* warehouse) {
    warehouse->numItems = 0;
}

void addItem(Warehouse* warehouse, char* name, int quantity) {
    if (warehouse->numItems >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full!\n");
        return;
    }

    Item item;
    strcpy(item.name, name);
    item.quantity = quantity;

    warehouse->items[warehouse->numItems] = item;
    warehouse->numItems++;
}

void removeItem(Warehouse* warehouse, char* name) {
    for (int i = 0; i < warehouse->numItems; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->numItems--;
            for (int j = i; j < warehouse->numItems; j++) {
                warehouse->items[j] = warehouse->items[j+1];
            }
            break;
        }
    }
}

void printWarehouseInventory(Warehouse* warehouse) {
    printf("Warehouse inventory:\n");
    for (int i = 0; i < warehouse->numItems; i++) {
        printf("%s - %d\n", warehouse->items[i].name, warehouse->items[i].quantity);
    }
}

int main() {
    Warehouse myWarehouse;
    initWarehouse(&myWarehouse);

    addItem(&myWarehouse, "Canned food", 10);
    addItem(&myWarehouse, "Water bottles", 20);
    addItem(&myWarehouse, "First aid kit", 5);

    printWarehouseInventory(&myWarehouse);

    removeItem(&myWarehouse, "Canned food");

    printWarehouseInventory(&myWarehouse);

    return 0;
}