//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEM_NAME_LENGTH 50
#define MAX_QUANTITY 100
#define MAX_WAREHOUSE_SIZE 10

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int current_size;
} Warehouse;

void initializeWarehouse(Warehouse *warehouse) {
    warehouse->current_size = 0;
}

int addItemToWarehouse(Warehouse *warehouse, const char *name, int quantity) {
    if (warehouse->current_size >= MAX_WAREHOUSE_SIZE) {
        return 1;
    }
    strcpy(warehouse->items[warehouse->current_size].name, name);
    warehouse->items[warehouse->current_size].quantity = quantity;
    warehouse->current_size++;
    return 0;
}

int removeItemFromWarehouse(Warehouse *warehouse, const char *name) {
    for (int i = 0; i < warehouse->current_size; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            for (int j = i; j < warehouse->current_size - 1; j++) {
                warehouse->items[j] = warehouse->items[j + 1];
            }
            warehouse->current_size--;
            return 1;
        }
    }
    return 0;
}

void displayWarehouse(const Warehouse *warehouse) {
    printf("Warehouse contents:\n");
    for (int i = 0; i < warehouse->current_size; i++) {
        printf("%s: %d\n", warehouse->items[i].name, warehouse->items[i].quantity);
    }
}

int main() {
    Warehouse myWarehouse;
    initializeWarehouse(&myWarehouse);

    if (addItemToWarehouse(&myWarehouse, "apple", 20)) {
        printf("Error: Warehouse is full.\n");
    } else {
        printf("Added item 'apple' with quantity 20.\n");
    }

    if (addItemToWarehouse(&myWarehouse, "banana", 30)) {
        printf("Error: Warehouse is full.\n");
    } else {
        printf("Added item 'banana' with quantity 30.\n");
    }

    if (addItemToWarehouse(&myWarehouse, "cherry", 40)) {
        printf("Error: Warehouse is full.\n");
    } else {
        printf("Added item 'cherry' with quantity 40.\n");
    }

    displayWarehouse(&myWarehouse);

    if (removeItemFromWarehouse(&myWarehouse, "apple")) {
        printf("Removed item 'apple'.\n");
    }

    displayWarehouse(&myWarehouse);

    return 0;
}