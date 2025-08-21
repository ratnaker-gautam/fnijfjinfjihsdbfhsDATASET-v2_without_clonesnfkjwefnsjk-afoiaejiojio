//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    char location[MAX_NAME_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
} Warehouse;

void addItem(Warehouse *warehouse, int id, const char *name, const char *location, int quantity) {
    if (warehouse->count < MAX_ITEMS) {
        Item newItem;
        newItem.id = id;
        strncpy(newItem.name, name, MAX_NAME_LENGTH);
        strncpy(newItem.location, location, MAX_NAME_LENGTH);
        newItem.quantity = quantity;

        warehouse->items[warehouse->count] = newItem;
        warehouse->count++;
        
        printf("[Sherlock's Insight] Added item: %s, Location: %s, Quantity: %d\n", name, location, quantity);
    } else {
        printf("[Watson's Worry] Warehouse is full! Cannot add more items.\n");
    }
}

void findItem(Warehouse *warehouse, const char *name) {
    printf("[Holmes' Investigation] Searching for item: %s\n", name);
    for (int i = 0; i < warehouse->count; ++i) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            printf("[Clue Found] Item: %s, Location: %s, Quantity: %d\n", warehouse->items[i].name, warehouse->items[i].location, warehouse->items[i].quantity);
            return;
        }
    }
    printf("[Holmes' Deduction] Item not found in the warehouse.\n");
}

void displayItems(const Warehouse *warehouse) {
    printf("[The Grand Reveal] All items in the warehouse:\n");
    for (int i = 0; i < warehouse->count; ++i) {
        printf("Item ID: %d | Name: %s | Location: %s | Quantity: %d\n", warehouse->items[i].id, warehouse->items[i].name, warehouse->items[i].location, warehouse->items[i].quantity);
    }
}

void removeItem(Warehouse *warehouse, const char *name) {
    printf("[The Case of Missing Items] Attempting to remove item: %s\n", name);
    for (int i = 0; i < warehouse->count; ++i) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            // Move the last item into the spot of the item to remove
            warehouse->items[i] = warehouse->items[--warehouse->count];
            printf("[Case Solved] Removed item: %s from the warehouse.\n", name);
            return;
        }
    }
    printf("[Missing Evidence] Item not found to remove.\n");
}

void trackDownThief(Warehouse *warehouse) {
    printf("[Watson's Reflection] Let's gather evidence...\n");
    // For simplicity, assuming we suspect the last item added was the thief's ploy
    if (warehouse->count > 0) {
        printf("[Holmes' Conclusion] The last item recorded might hold a secret:\n");
        Item lastItem = warehouse->items[warehouse->count - 1];
        printf("Suspected Item: %s | Location: %s | Quantity: %d\n", lastItem.name, lastItem.location, lastItem.quantity);
        printf("[Final Analysis] Has the culprit been apprehended?\n");
    } else {
        printf("[Holmes' Sadness] No items to suspect... the case remains cold.\n");
    }
}

int main() {
    Warehouse warehouse = {0};

    addItem(&warehouse, 1, "Mystic Paint", "Aisle 3B", 10);
    addItem(&warehouse, 2, "Enigmatic Gears", "Aisle 7A", 5);
    addItem(&warehouse, 3, "Disappearing Ink", "Aisle 1C", 3);
    
    displayItems(&warehouse);
    
    findItem(&warehouse, "Enigmatic Gears");
    removeItem(&warehouse, "Mystic Paint");
    
    displayItems(&warehouse);
    
    trackDownThief(&warehouse);
    
    return 0;
}