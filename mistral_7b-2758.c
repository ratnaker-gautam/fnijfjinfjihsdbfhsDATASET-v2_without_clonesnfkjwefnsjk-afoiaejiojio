//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char name[50];
    int qty;
    char location[10];
} InventoryItem;

typedef struct {
    int id;
    char name[50];
    int qty;
    InventoryItem items[10];
} Warehouse;

void initWarehouse(Warehouse* warehouse, const char* name, int capacity) {
    strcpy(warehouse->name, name);
    warehouse->id = rand() % 1000 + 1;
    warehouse->qty = capacity;
}

void addItem(Warehouse* warehouse, const char* name, int qty, const char* location) {
    for (int i = 0; i < warehouse->qty; i++) {
        if (warehouse->items[i].qty == 0) {
            strcpy(warehouse->items[i].name, name);
            warehouse->items[i].qty = qty;
            strcpy(warehouse->items[i].location, location);
            break;
        }
    }
}

void removeItem(Warehouse* warehouse, const char* name, const char* location) {
    for (int i = 0; i < warehouse->qty; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0 && strcmp(warehouse->items[i].location, location) == 0) {
            warehouse->items[i].qty = 0;
            break;
        }
    }
}

void printInventory(const Warehouse* warehouse) {
    printf("%s Warehouse Inventory:\n", warehouse->name);
    for (int i = 0; i < warehouse->qty; i++) {
        if (warehouse->items[i].qty > 0) {
            printf("%s (Location: %s) - Qty: %d\n", warehouse->items[i].name, warehouse->items[i].location, warehouse->items[i].qty);
        }
    }
}

int main() {
    srand(time(NULL));
    Warehouse myWarehouse;
    initWarehouse(&myWarehouse, "Silly Billy's Silly Warehouse", 5);
    addItem(&myWarehouse, "Tickle Me Tomatoes", 12, "Aisle 5, Bin 13");
    addItem(&myWarehouse, "Laughing Lettuce", 7, "Aisle 3, Shelf B");
    addItem(&myWarehouse, "Giggle Gourds", 3, "Aisle 1, Shelf D");
    printInventory(&myWarehouse);

    removeItem(&myWarehouse, "Tickle Me Tomatoes", "Aisle 5, Bin 13");
    printInventory(&myWarehouse);

    printf("\nWe ran out of %s! Better restock!\n", "Laughing Lettuce");

    addItem(&myWarehouse, "Laughing Lettuce", 15, "Aisle 3, Shelf B");
    printInventory(&myWarehouse);

    return 0;
}