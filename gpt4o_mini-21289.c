//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
} Warehouse;

void initWarehouse(Warehouse *warehouse) {
    warehouse->count = 0;
}

void addItem(Warehouse *warehouse, int id, const char *name, int quantity, float price) {
    if (warehouse->count >= MAX_ITEMS) {
        printf("Warehouse is full! Cannot add more items.\n");
        return;
    }
    warehouse->items[warehouse->count].id = id;
    strncpy(warehouse->items[warehouse->count].name, name, MAX_NAME_LEN - 1);
    warehouse->items[warehouse->count].quantity = quantity;
    warehouse->items[warehouse->count].price = price;
    warehouse->count++;
}

void removeItem(Warehouse *warehouse, int id) {
    for (int i = 0; i < warehouse->count; i++) {
        if (warehouse->items[i].id == id) {
            for (int j = i; j < warehouse->count - 1; j++) {
                warehouse->items[j] = warehouse->items[j + 1];
            }
            warehouse->count--;
            printf("Item with ID %d removed from warehouse.\n", id);
            return;
        }
    }
    printf("Item with ID %d not found in warehouse.\n", id);
}

void displayItems(const Warehouse *warehouse) {
    if (warehouse->count == 0) {
        printf("Warehouse is empty.\n");
        return;
    }
    printf("ID\tName\t\tQuantity\tPrice\n");
    printf("--------------------------------------------\n");
    for (int i = 0; i < warehouse->count; i++) {
        printf("%d\t%s\t%d\t\t%.2f\n", warehouse->items[i].id,
               warehouse->items[i].name,
               warehouse->items[i].quantity,
               warehouse->items[i].price);
    }
}

void updateItem(Warehouse *warehouse, int id, int quantity) {
    for (int i = 0; i < warehouse->count; i++) {
        if (warehouse->items[i].id == id) {
            warehouse->items[i].quantity = quantity;
            printf("Item with ID %d updated. New quantity: %d\n", id, quantity);
            return;
        }
    }
    printf("Item with ID %d not found in warehouse.\n", id);
}

void searchItem(const Warehouse *warehouse, int id) {
    for (int i = 0; i < warehouse->count; i++) {
        if (warehouse->items[i].id == id) {
            printf("Item found: ID: %d, Name: %s, Quantity: %d, Price: %.2f\n",
                   warehouse->items[i].id, warehouse->items[i].name,
                   warehouse->items[i].quantity, warehouse->items[i].price);
            return;
        }
    }
    printf("Item with ID %d not found in warehouse.\n", id);
}

void freeWarehouse(Warehouse *warehouse) {
    warehouse->count = 0; // Reset the count to free up warehouse
    printf("Warehouse cleared.\n");
}

int main() {
    Warehouse warehouse;
    initWarehouse(&warehouse);

    addItem(&warehouse, 1, "Item A", 10, 12.99);
    addItem(&warehouse, 2, "Item B", 5, 23.50);
    addItem(&warehouse, 3, "Item C", 20, 7.99);
    displayItems(&warehouse);

    updateItem(&warehouse, 2, 15);
    displayItems(&warehouse);

    searchItem(&warehouse, 1);
    removeItem(&warehouse, 2);
    displayItems(&warehouse);

    freeWarehouse(&warehouse);
    return 0;
}