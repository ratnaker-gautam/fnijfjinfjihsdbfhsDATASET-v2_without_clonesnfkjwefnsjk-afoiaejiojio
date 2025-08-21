//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_ID_LENGTH 20

typedef struct {
    char id[MAX_ID_LENGTH];
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int itemCount;
} Warehouse;

// Function to initialize the warehouse
void initializeWarehouse(Warehouse *warehouse) {
    warehouse->itemCount = 0;
}

// Function to add an item to the warehouse
void addItem(Warehouse *warehouse, const char *id, const char *name, int quantity, float price) {
    if (warehouse->itemCount < MAX_ITEMS) {
        Item newItem;
        strncpy(newItem.id, id, MAX_ID_LENGTH);
        strncpy(newItem.name, name, MAX_NAME_LENGTH);
        newItem.quantity = quantity;
        newItem.price = price;
        warehouse->items[warehouse->itemCount++] = newItem;
        printf("Item '%s' added to the warehouse.\n", name);
    } else {
        printf("Warehouse is full. Cannot add more items.\n");
    }
}

// Function to display all items in the warehouse
void displayItems(const Warehouse *warehouse) {
    printf("\nWarehouse Inventory:\n");
    printf("---------------------\n");
    for (int i = 0; i < warehouse->itemCount; i++) {
        Item item = warehouse->items[i];
        printf("ID: %s | Name: %s | Quantity: %d | Price: %.2f\n", item.id, item.name, item.quantity, item.price);
    }
    printf("---------------------\n");
}

// Function to search for an item by its ID
Item* findItemById(Warehouse *warehouse, const char *id) {
    for (int i = 0; i < warehouse->itemCount; i++) {
        if (strcmp(warehouse->items[i].id, id) == 0) {
            return &warehouse->items[i];
        }
    }
    return NULL;
}

// Function to update the quantity of an item
void updateItemQuantity(Warehouse *warehouse, const char *id, int newQuantity) {
    Item *item = findItemById(warehouse, id);
    if (item != NULL) {
        item->quantity = newQuantity;
        printf("Updated item '%s' quantity to %d.\n", item->name, newQuantity);
    } else {
        printf("Item with ID '%s' not found.\n", id);
    }
}

// Function to remove an item from the warehouse
void removeItem(Warehouse *warehouse, const char *id) {
    for (int i = 0; i < warehouse->itemCount; i++) {
        if (strcmp(warehouse->items[i].id, id) == 0) {
            // Shift items left
            for (int j = i; j < warehouse->itemCount - 1; j++) {
                warehouse->items[j] = warehouse->items[j + 1];
            }
            warehouse->itemCount--;
            printf("Item with ID '%s' removed from the warehouse.\n", id);
            return;
        }
    }
    printf("Item with ID '%s' not found.\n", id);
}

// Function to calculate total inventory value
float calculateTotalValue(const Warehouse *warehouse) {
    float totalValue = 0.0;
    for (int i = 0; i < warehouse->itemCount; i++) {
        totalValue += warehouse->items[i].quantity * warehouse->items[i].price;
    }
    return totalValue;
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);

    // Adding items to the warehouse
    addItem(&warehouse, "A001", "Quantum Battery", 50, 199.99);
    addItem(&warehouse, "B002", "Holo-Projector", 30, 399.99);
    addItem(&warehouse, "C003", "AI Drone", 15, 499.99);
    addItem(&warehouse, "D004", "Teleportation Device", 5, 9999.99);

    // Displaying all items
    displayItems(&warehouse);

    // Updating an item quantity
    updateItemQuantity(&warehouse, "B002", 20);
    displayItems(&warehouse);

    // Remove an item
    removeItem(&warehouse, "C003");
    displayItems(&warehouse);

    // Calculate total inventory value
    float totalValue = calculateTotalValue(&warehouse);
    printf("Total Inventory Value: $%.2f\n", totalValue);

    return 0;
}