//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Item structure
typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

// Warehouse structure
typedef struct Warehouse {
    Item items[100];
    int itemCount;
} Warehouse;

// Function to add an item to the warehouse
void addItem(Warehouse *warehouse, Item item) {
    warehouse->items[warehouse->itemCount] = item;
    warehouse->itemCount++;
}

// Function to remove an item from the warehouse
void removeItem(Warehouse *warehouse, char *itemName) {
    for (int i = 0; i < warehouse->itemCount; i++) {
        if (strcmp(warehouse->items[i].name, itemName) == 0) {
            for (int j = i; j < warehouse->itemCount - 1; j++) {
                warehouse->items[j] = warehouse->items[j + 1];
            }
            warehouse->itemCount--;
            break;
        }
    }
}

// Function to find an item in the warehouse
Item *findItem(Warehouse *warehouse, char *itemName) {
    for (int i = 0; i < warehouse->itemCount; i++) {
        if (strcmp(warehouse->items[i].name, itemName) == 0) {
            return &warehouse->items[i];
        }
    }
    return NULL;
}

// Function to print the warehouse inventory
void printInventory(Warehouse *warehouse) {
    printf("Warehouse Inventory:\n");
    for (int i = 0; i < warehouse->itemCount; i++) {
        printf("Item: %s, Quantity: %d, Price: %.2f\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

int main() {
    // Create a new warehouse
    Warehouse warehouse;
    warehouse.itemCount = 0;

    // Add some items to the warehouse
    Item item1 = {"Ball", 10, 1.99};
    addItem(&warehouse, item1);
    Item item2 = {"Book", 5, 4.99};
    addItem(&warehouse, item2);
    Item item3 = {"Computer", 2, 999.99};
    addItem(&warehouse, item3);

    // Print the warehouse inventory
    printInventory(&warehouse);

    // Find an item in the warehouse
    Item *item4 = findItem(&warehouse, "Book");
    if (item4 != NULL) {
        printf("Found item: %s\n", item4->name);
    } else {
        printf("Item not found\n");
    }

    // Remove an item from the warehouse
    removeItem(&warehouse, "Computer");
    printInventory(&warehouse);

    return 0;
}