//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEM_NAME_LEN 50
#define MAX_WAREHOUSE_SIZE 10
#define MAX_STOCK_SIZE 100

typedef struct {
    char name[MAX_ITEM_NAME_LEN];
    int stock;
} Item;

typedef struct {
    Item items[MAX_STOCK_SIZE];
    int current_stock;
} Warehouse;

void initWarehouse(Warehouse *warehouse) {
    warehouse->current_stock = 0;
}

void addItemToWarehouse(Warehouse *warehouse, const char *name, int stock) {
    if (warehouse->current_stock < MAX_STOCK_SIZE) {
        strcpy(warehouse->items[warehouse->current_stock].name, name);
        warehouse->items[warehouse->current_stock].stock = stock;
        warehouse->current_stock++;
        printf("Item '%s' added to warehouse with stock %d!\n", name, stock);
    } else {
        printf("Warehouse is full! Cannot add item '%s' with stock %d.\n", name, stock);
    }
}

void removeItemFromWarehouse(Warehouse *warehouse, const char *name) {
    int i;
    for (i = 0; i < warehouse->current_stock; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            if (warehouse->items[i].stock > 0) {
                warehouse->items[i].stock--;
                printf("Item '%s' removed from warehouse with quantity %d.\n", name, 1);
            } else {
                printf("Item '%s' not found in warehouse or out of stock.\n", name);
            }
            break;
        }
    }
}

void displayWarehouseInventory(const Warehouse *warehouse) {
    int i;
    printf("\nCurrent inventory in the warehouse:\n");
    for (i = 0; i < warehouse->current_stock; i++) {
        printf("%s : %d\n", warehouse->items[i].name, warehouse->items[i].stock);
    }
}

int main() {
    Warehouse myWarehouse;
    initWarehouse(&myWarehouse);

    addItemToWarehouse(&myWarehouse, "iPhone 12", 50);
    addItemToWarehouse(&myWarehouse, "Samsung S21", 30);
    addItemToWarehouse(&myWarehouse, "Sony Xperia 1 III", 20);
    addItemToWarehouse(&myWarehouse, "Nokia 3310", 10);

    displayWarehouseInventory(&myWarehouse);

    removeItemFromWarehouse(&myWarehouse, "iPhone 12");
    removeItemFromWarehouse(&myWarehouse, "Samsung S21");

    displayWarehouseInventory(&myWarehouse);

    return 0;
}