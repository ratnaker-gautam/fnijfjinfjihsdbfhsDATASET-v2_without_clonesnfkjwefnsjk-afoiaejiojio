//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define ITEM_NAME_LENGTH 50

typedef struct {
    int id;
    char name[ITEM_NAME_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
} Warehouse;

void initializeWarehouse(Warehouse *warehouse) {
    warehouse->count = 0;
}

int addItem(Warehouse *warehouse, const char *itemName, int quantity) {
    if (warehouse->count >= MAX_ITEMS) {
        printf("Warehouse is full, cannot add more items.\n");
        return -1;
    }
    
    Item newItem;
    newItem.id = warehouse->count + 1; // Simple ID assignment
    strncpy(newItem.name, itemName, ITEM_NAME_LENGTH);
    newItem.quantity = quantity;

    warehouse->items[warehouse->count] = newItem;
    warehouse->count++;
    return newItem.id;
}

void displayItems(const Warehouse *warehouse) {
    printf("Current items in the warehouse:\n");
    for (int i = 0; i < warehouse->count; i++) {
        printf("ID: %d, Name: %s, Quantity: %d\n",
               warehouse->items[i].id,
               warehouse->items[i].name,
               warehouse->items[i].quantity);
    }
}

Item* findItem(Warehouse *warehouse, int id) {
    for (int i = 0; i < warehouse->count; i++) {
        if (warehouse->items[i].id == id) {
            return &warehouse->items[i];
        }
    }
    return NULL;
}

int removeItem(Warehouse *warehouse, int id) {
    Item *item = findItem(warehouse, id);
    if (item == NULL) {
        printf("Item with ID %d not found.\n", id);
        return -1;
    }

    // Shift items down to remove the item
    for (int i = (item - warehouse->items); i < warehouse->count - 1; i++) {
        warehouse->items[i] = warehouse->items[i + 1];
    }
    warehouse->count--;
    printf("Item with ID %d removed from the warehouse.\n", id);
    return 0;
}

void updateItemQuantity(Warehouse *warehouse, int id, int newQuantity) {
    Item *item = findItem(warehouse, id);
    if (item == NULL) {
        printf("Item with ID %d not found.\n", id);
        return;
    }
    item->quantity = newQuantity;
    printf("Quantity for item ID %d updated to %d.\n", id, newQuantity);
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);

    addItem(&warehouse, "Widget", 25);
    addItem(&warehouse, "Gadget", 15);
    addItem(&warehouse, "Doodad", 5);

    displayItems(&warehouse);

    updateItemQuantity(&warehouse, 2, 20);
    
    displayItems(&warehouse);

    removeItem(&warehouse, 3);
    
    displayItems(&warehouse);

    return 0;
}