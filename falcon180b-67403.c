//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_ITEM_NAME_LENGTH 50
#define MAX_ITEM_QUANTITY 100

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int quantity;
} Item;

typedef struct {
    int size;
    int numItems;
    Item items[MAX_WAREHOUSE_SIZE];
} Warehouse;

void initWarehouse(Warehouse *warehouse) {
    warehouse->size = MAX_WAREHOUSE_SIZE;
    warehouse->numItems = 0;
}

void addItem(Warehouse *warehouse, char *name, int quantity) {
    if (warehouse->numItems >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full!\n");
        return;
    }

    int i;
    for (i = 0; i < warehouse->numItems; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->items[i].quantity += quantity;
            printf("Item %s quantity increased to %d.\n", name, warehouse->items[i].quantity);
            return;
        }
    }

    strcpy(warehouse->items[warehouse->numItems].name, name);
    warehouse->items[warehouse->numItems].quantity = quantity;
    printf("Item %s added to warehouse.\n", name);
    warehouse->numItems++;
}

void removeItem(Warehouse *warehouse, char *name, int quantity) {
    int i;
    for (i = 0; i < warehouse->numItems; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            if (warehouse->items[i].quantity >= quantity) {
                warehouse->items[i].quantity -= quantity;
                printf("Item %s quantity decreased to %d.\n", name, warehouse->items[i].quantity);
            } else {
                printf("Not enough quantity of item %s in warehouse.\n", name);
            }
            return;
        }
    }

    printf("Item %s not found in warehouse.\n", name);
}

void displayWarehouse(Warehouse *warehouse) {
    printf("Warehouse contents:\n");
    int i;
    for (i = 0; i < warehouse->numItems; i++) {
        printf("%s: %d\n", warehouse->items[i].name, warehouse->items[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    initWarehouse(&warehouse);

    addItem(&warehouse, "Apples", 50);
    addItem(&warehouse, "Oranges", 25);
    addItem(&warehouse, "Bananas", 75);

    displayWarehouse(&warehouse);

    removeItem(&warehouse, "Apples", 10);

    displayWarehouse(&warehouse);

    return 0;
}