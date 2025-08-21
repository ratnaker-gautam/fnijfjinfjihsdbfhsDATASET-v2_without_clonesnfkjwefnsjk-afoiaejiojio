//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: configurable
#define WAREHOUSE_SIZE 10
#define MIN_STOCK 5
#define MAX_STOCK 50

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int stock;
} Item;

typedef struct {
    Item items[WAREHOUSE_SIZE];
    int capacity;
    int count;
} Warehouse;

void initWarehouse(Warehouse *warehouse) {
    warehouse->capacity = WAREHOUSE_SIZE;
    warehouse->count = 0;
}

int addItem(Warehouse *warehouse, const char *name, int stock) {
    if (warehouse->count >= warehouse->capacity) {
        return 0;
    }
    strcpy(warehouse->items[warehouse->count].name, name);
    warehouse->items[warehouse->count].stock = stock;
    warehouse->count++;
    return 1;
}

void displayWarehouse(const Warehouse *warehouse) {
    for (int i = 0; i < warehouse->count; i++) {
        printf("%s: %d\n", warehouse->items[i].name, warehouse->items[i].stock);
    }
}

void adjustStock(Warehouse *warehouse, const char *name, int delta) {
    for (int i = 0; i < warehouse->count; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->items[i].stock += delta;
            if (warehouse->items[i].stock < MIN_STOCK) {
                warehouse->items[i].stock = MIN_STOCK;
            } else if (warehouse->items[i].stock > MAX_STOCK) {
                warehouse->items[i].stock = MAX_STOCK;
            }
            return;
        }
    }
}

int main() {
    Warehouse warehouse;
    initWarehouse(&warehouse);

    addItem(&warehouse, "Apple", 20);
    addItem(&warehouse, "Banana", 15);
    addItem(&warehouse, "Orange", 30);

    displayWarehouse(&warehouse);

    adjustStock(&warehouse, "Apple", 5);
    adjustStock(&warehouse, "Orange", -10);

    printf("\nAfter adjusting stock:\n");
    displayWarehouse(&warehouse);

    return 0;
}