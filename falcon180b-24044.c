//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: calm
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

void initWarehouse(Warehouse *warehouse) {
    warehouse->numItems = 0;
}

void addItem(Warehouse *warehouse, char *name, int quantity) {
    if (warehouse->numItems >= MAX_WAREHOUSE_SIZE) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    Item *item = &warehouse->items[warehouse->numItems];
    strcpy(item->name, name);
    item->quantity = quantity;
    warehouse->numItems++;
}

void removeItem(Warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->numItems; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->numItems--;
            break;
        }
    }
}

void displayItems(Warehouse *warehouse) {
    printf("Warehouse Items:\n");
    printf("-----------------\n");
    printf("Name\tQuantity\n");
    printf("-----------------\n");

    int i;
    for (i = 0; i < warehouse->numItems; i++) {
        printf("%-50s\t%d\n", warehouse->items[i].name, warehouse->items[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    initWarehouse(&warehouse);

    addItem(&warehouse, "Apples", 100);
    addItem(&warehouse, "Oranges", 200);
    addItem(&warehouse, "Bananas", 300);

    displayItems(&warehouse);

    removeItem(&warehouse, "Apples");

    displayItems(&warehouse);

    return 0;
}