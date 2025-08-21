//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_ITEM_NAME_SIZE 50
#define MAX_ITEM_QUANTITY 100

typedef struct {
    char name[MAX_ITEM_NAME_SIZE];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int current_size;
} Warehouse;

void initializeWarehouse(Warehouse* warehouse) {
    warehouse->current_size = 0;
}

int addItem(Warehouse* warehouse, const char* name, int quantity) {
    if (warehouse->current_size >= MAX_WAREHOUSE_SIZE) {
        return 0;
    }

    strcpy(warehouse->items[warehouse->current_size].name, name);
    warehouse->items[warehouse->current_size].quantity = quantity;
    warehouse->current_size++;

    return 1;
}

int removeItem(Warehouse* warehouse, const char* name, int* removedQuantity) {
    for (int i = 0; i < warehouse->current_size; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            if (warehouse->items[i].quantity <= 0) {
                return 0;
            }

            *removedQuantity = warehouse->items[i].quantity;
            warehouse->items[i].quantity = 0;
            warehouse->current_size--;
            for (int j = i; j < warehouse->current_size; j++) {
                strcpy(warehouse->items[j].name, warehouse->items[j + 1].name);
            }
            return 1;
        }
    }

    return 0;
}

void printWarehouse(const Warehouse* warehouse) {
    printf("Warehouse contents:\n");
    for (int i = 0; i < warehouse->current_size; i++) {
        printf("%s: %d\n", warehouse->items[i].name, warehouse->items[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);

    if (!addItem(&warehouse, "Laptop", 5)) {
        printf("Failed to add item to warehouse.\n");
        return 1;
    }

    if (!addItem(&warehouse, "Monitor", 3)) {
        printf("Failed to add item to warehouse.\n");
        return 1;
    }

    if (!addItem(&warehouse, "Mouse", 10)) {
        printf("Failed to add item to warehouse.\n");
        return 1;
    }

    printWarehouse(&warehouse);

    int removedQuantity;
    if (!removeItem(&warehouse, "Monitor", &removedQuantity)) {
        printf("Failed to remove item from warehouse.\n");
        return 1;
    }

    printf("Removed %d monitors from warehouse.\n", removedQuantity);
    printWarehouse(&warehouse);

    return 0;
}