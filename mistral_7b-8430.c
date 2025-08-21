//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
} Warehouse;

void initWarehouse(Warehouse *warehouse) {
    warehouse->count = 0;
}

bool addItem(Warehouse *warehouse, const char *name, int quantity) {
    if (warehouse->count < MAX_ITEMS) {
        strcpy(warehouse->items[warehouse->count].name, name);
        warehouse->items[warehouse->count].quantity = quantity;
        warehouse->count++;
        return true;
    } else {
        printf("Warehouse is full!\n");
        return false;
    }
}

bool removeItem(Warehouse *warehouse, const char *name) {
    for (int i = 0; i < warehouse->count; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            for (int j = i; j < warehouse->count - 1; j++) {
                warehouse->items[j] = warehouse->items[j + 1];
            }
            warehouse->count--;
            return true;
        }
    }
    printf("Item not found in the warehouse!\n");
    return false;
}

void printWarehouse(const Warehouse *warehouse) {
    printf("Items in the Warehouse:\n");
    for (int i = 0; i < warehouse->count; i++) {
        printf("%s: %d\n", warehouse->items[i].name, warehouse->items[i].quantity);
    }
}

int main() {
    Warehouse myWarehouse;
    initWarehouse(&myWarehouse);

    printf("Let's manage our happy warehouse!\n");

    addItem(&myWarehouse, "Apples", 50);
    addItem(&myWarehouse, "Oranges", 30);
    addItem(&myWarehouse, "Bananas", 20);
    addItem(&myWarehouse, "Mangoes", 40);

    printWarehouse(&myWarehouse);

    removeItem(&myWarehouse, "Oranges");

    printWarehouse(&myWarehouse);

    return 0;
}