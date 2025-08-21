//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define MAX_NAME_SIZE 50
#define MAX_QUANTITY 100

typedef struct {
    char name[MAX_NAME_SIZE];
    int quantity;
    int location;
} Item;

typedef struct {
    Item items[MAX_SIZE];
    int size;
} Warehouse;

void initWarehouse(Warehouse* warehouse) {
    warehouse->size = 0;
}

int addItem(Warehouse* warehouse, char* name, int quantity, int location) {
    if (warehouse->size >= MAX_SIZE) {
        return -1;
    }

    strcpy(warehouse->items[warehouse->size].name, name);
    warehouse->items[warehouse->size].quantity = quantity;
    warehouse->items[warehouse->size].location = location;

    warehouse->size++;

    return 0;
}

int removeItem(Warehouse* warehouse, char* name) {
    for (int i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->size--;

            for (int j = i; j < warehouse->size; j++) {
                strcpy(warehouse->items[j].name, warehouse->items[j + 1].name);
                warehouse->items[j].quantity = warehouse->items[j + 1].quantity;
                warehouse->items[j].location = warehouse->items[j + 1].location;
            }

            return 0;
        }
    }

    return -1;
}

int updateItemQuantity(Warehouse* warehouse, char* name, int quantity) {
    for (int i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->items[i].quantity = quantity;

            return 0;
        }
    }

    return -1;
}

int updateItemLocation(Warehouse* warehouse, char* name, int location) {
    for (int i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->items[i].location = location;

            return 0;
        }
    }

    return -1;
}

void printWarehouse(Warehouse* warehouse) {
    for (int i = 0; i < warehouse->size; i++) {
        printf("Name: %s\nQuantity: %d\nLocation: %d\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].location);
    }
}

int main() {
    Warehouse warehouse;
    initWarehouse(&warehouse);

    addItem(&warehouse, "Apple", 100, 1);
    addItem(&warehouse, "Banana", 50, 2);
    addItem(&warehouse, "Orange", 200, 3);

    printWarehouse(&warehouse);

    removeItem(&warehouse, "Banana");

    printWarehouse(&warehouse);

    updateItemQuantity(&warehouse, "Apple", 75);

    printWarehouse(&warehouse);

    updateItemLocation(&warehouse, "Orange", 1);

    printWarehouse(&warehouse);

    return 0;
}