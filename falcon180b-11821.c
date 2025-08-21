//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

struct Item {
    int id;
    char name[50];
    int quantity;
    float price;
};

struct Warehouse {
    struct Item items[MAX_SIZE];
    int size;
};

void initializeWarehouse(struct Warehouse* warehouse) {
    warehouse->size = 0;
}

void addItem(struct Warehouse* warehouse, struct Item item) {
    if (warehouse->size >= MAX_SIZE) {
        printf("Warehouse is full. Cannot add more items.\n");
        return;
    }

    strcpy(warehouse->items[warehouse->size].name, item.name);
    warehouse->items[warehouse->size].id = item.id;
    warehouse->items[warehouse->size].quantity = item.quantity;
    warehouse->items[warehouse->size].price = item.price;

    warehouse->size++;
}

void removeItem(struct Warehouse* warehouse, int id) {
    int i;

    for (i = 0; i < warehouse->size; i++) {
        if (warehouse->items[i].id == id) {
            printf("Item with ID %d removed from the warehouse.\n", id);
            warehouse->size--;

            memmove(&warehouse->items[i], &warehouse->items[i+1], (warehouse->size - i - 1) * sizeof(struct Item));
            return;
        }
    }

    printf("Item not found in the warehouse.\n");
}

void displayItems(struct Warehouse* warehouse) {
    int i;

    for (i = 0; i < warehouse->size; i++) {
        printf("ID: %d, Name: %s, Quantity: %d, Price: %.2f\n", warehouse->items[i].id, warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

void main() {
    struct Warehouse warehouse;
    initializeWarehouse(&warehouse);

    struct Item item1 = {1, "Apple", 100, 0.50};
    struct Item item2 = {2, "Banana", 200, 0.75};

    addItem(&warehouse, item1);
    addItem(&warehouse, item2);

    displayItems(&warehouse);

    removeItem(&warehouse, 1);

    displayItems(&warehouse);
}