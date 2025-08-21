//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_ITEM_NAME_LEN 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_ITEM_NAME_LEN];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int numItems;
} Warehouse;

void initWarehouse(Warehouse* warehouse) {
    memset(warehouse, 0, sizeof(Warehouse));
}

int addItem(Warehouse* warehouse, char* name, int quantity) {
    if (warehouse->numItems >= MAX_WAREHOUSE_SIZE) {
        printf("Error: Warehouse is full.\n");
        return -1;
    }

    strncpy(warehouse->items[warehouse->numItems].name, name, MAX_ITEM_NAME_LEN);
    warehouse->items[warehouse->numItems].quantity = quantity;
    warehouse->numItems++;

    return 0;
}

int removeItem(Warehouse* warehouse, char* name) {
    int i;
    for (i = 0; i < warehouse->numItems; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->numItems--;
            memmove(&warehouse->items[i], &warehouse->items[i+1], sizeof(Item) * (MAX_WAREHOUSE_SIZE - i - 1));
            return 0;
        }
    }

    printf("Error: Item not found.\n");
    return -1;
}

int updateItemQuantity(Warehouse* warehouse, char* name, int quantity) {
    int i;
    for (i = 0; i < warehouse->numItems; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->items[i].quantity = quantity;
            return 0;
        }
    }

    printf("Error: Item not found.\n");
    return -1;
}

void printWarehouse(Warehouse* warehouse) {
    printf("Warehouse:\n");
    printf("==========\n");

    printf("Item\t\tQuantity\n");
    printf("--------------------\n");

    int i;
    for (i = 0; i < warehouse->numItems; i++) {
        printf("%-50s\t%d\n", warehouse->items[i].name, warehouse->items[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    initWarehouse(&warehouse);

    addItem(&warehouse, "Apples", 500);
    addItem(&warehouse, "Oranges", 300);
    addItem(&warehouse, "Bananas", 200);

    printWarehouse(&warehouse);

    removeItem(&warehouse, "Apples");

    printWarehouse(&warehouse);

    updateItemQuantity(&warehouse, "Oranges", 400);

    printWarehouse(&warehouse);

    return 0;
}