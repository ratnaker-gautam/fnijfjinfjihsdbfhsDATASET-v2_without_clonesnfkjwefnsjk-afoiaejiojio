//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_ITEM_NAME_LENGTH 50
#define MAX_ITEM_QUANTITY 100

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int quantity;
    int location;
} Item;

typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int numItems;
} Warehouse;

void initializeWarehouse(Warehouse *warehouse) {
    warehouse->numItems = 0;
}

void addItem(Warehouse *warehouse, char *name, int quantity) {
    if (warehouse->numItems >= MAX_WAREHOUSE_SIZE) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    Item newItem;
    strcpy(newItem.name, name);
    newItem.quantity = quantity;
    newItem.location = warehouse->numItems;

    warehouse->items[warehouse->numItems] = newItem;
    warehouse->numItems++;
}

void removeItem(Warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->numItems; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->items[i].quantity = 0;
            warehouse->numItems--;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void updateItemQuantity(Warehouse *warehouse, char *name, int quantity) {
    int i;
    for (i = 0; i < warehouse->numItems; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void displayItemList(Warehouse *warehouse) {
    printf("Item List:\n");
    printf("-----------------\n");
    printf("Name\tQuantity\tLocation\n");

    int i;
    for (i = 0; i < warehouse->numItems; i++) {
        printf("%-20s\t%d\t%d\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].location);
    }
}

void main() {
    Warehouse myWarehouse;
    initializeWarehouse(&myWarehouse);

    addItem(&myWarehouse, "Apples", 500);
    addItem(&myWarehouse, "Oranges", 300);
    addItem(&myWarehouse, "Bananas", 200);

    displayItemList(&myWarehouse);

    updateItemQuantity(&myWarehouse, "Apples", 1000);

    displayItemList(&myWarehouse);

    removeItem(&myWarehouse, "Oranges");

    displayItemList(&myWarehouse);
}