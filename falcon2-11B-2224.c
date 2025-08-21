//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

// Define a structure to represent a warehouse item
struct WarehouseItem {
    char* name;
    int quantity;
    double price;
};

// Define a function to print the details of a warehouse item
void printWarehouseItem(struct WarehouseItem item) {
    printf("Name: %s\n", item.name);
    printf("Quantity: %d\n", item.quantity);
    printf("Price: $%.2f\n", item.price);
}

// Define a function to add a new warehouse item
void addWarehouseItem(struct WarehouseItem* items, int capacity) {
    int newItemIndex = -1;

    // Check if there is enough space to add the new item
    if (items[capacity - 1].quantity < capacity) {
        newItemIndex = capacity;

        // Allocate memory for the new item and copy its details
        struct WarehouseItem newItem = {NULL, 0, 0.0};
        items[newItemIndex] = newItem;
    }

    // Print the details of the added item
    if (newItemIndex >= 0) {
        printf("Added item '%s' with quantity %d and price $%.2f.\n",
               items[newItemIndex].name, items[newItemIndex].quantity,
               items[newItemIndex].price);
    }
}

// Define a function to remove a warehouse item
void removeWarehouseItem(struct WarehouseItem* items, int capacity, char* name) {
    int itemIndex = -1;

    // Search for the item to remove
    for (int i = 0; i < capacity; i++) {
        if (strcmp(items[i].name, name) == 0) {
            itemIndex = i;
            break;
        }
    }

    // Print the details of the removed item
    if (itemIndex >= 0) {
        printf("Removed item '%s' with quantity %d and price $%.2f.\n",
               items[itemIndex].name, items[itemIndex].quantity,
               items[itemIndex].price);

        // Update the quantity of the remaining items
        for (int i = itemIndex + 1; i < capacity; i++) {
            items[i - 1].quantity += items[i].quantity;
        }

        // Remove the item from the list
        for (int i = itemIndex; i < capacity - 1; i++) {
            items[i] = items[i + 1];
        }

        // Free the memory of the removed item
        free(items[itemIndex].name);
        items[itemIndex].name = NULL;
    }
}

// Define a function to update the quantity of a warehouse item
void updateWarehouseItemQuantity(struct WarehouseItem* items, int capacity, char* name, int newQuantity) {
    int itemIndex = -1;

    // Search for the item to update
    for (int i = 0; i < capacity; i++) {
        if (strcmp(items[i].name, name) == 0) {
            itemIndex = i;
            break;
        }
    }

    // Print the details of the updated item
    if (itemIndex >= 0) {
        printf("Updated item '%s' with new quantity %d and price $%.2f.\n",
               items[itemIndex].name, newQuantity, items[itemIndex].price);

        // Update the quantity of the item
        items[itemIndex].quantity = newQuantity;
    }
}

// Define a function to calculate the total value of all items in the warehouse
double calculateTotalValue(struct WarehouseItem* items, int capacity) {
    double totalValue = 0.0;

    // Calculate the total value of all items
    for (int i = 0; i < capacity; i++) {
        totalValue += items[i].quantity * items[i].price;
    }

    return totalValue;
}

int main() {
    struct WarehouseItem items[100];

    // Initialize the items with some initial values
    items[0].name = "Widget A";
    items[0].quantity = 100;
    items[0].price = 10.0;

    items[1].name = "Widget B";
    items[1].quantity = 50;
    items[1].price = 20.0;

    items[2].name = "Widget C";
    items[2].quantity = 200;
    items[2].price = 30.0;

    int capacity = sizeof(items) / sizeof(items[0]);

    // Print the initial details of the items
    printf("Initial items:\n");
    for (int i = 0; i < capacity; i++) {
        printWarehouseItem(items[i]);
    }

    // Add a new item
    addWarehouseItem(items, capacity);

    // Print the updated details of the items
    printf("Updated items:\n");
    for (int i = 0; i < capacity; i++) {
        printWarehouseItem(items[i]);
    }

    // Remove an item
    removeWarehouseItem(items, capacity, "Widget B");

    // Print the updated details of the items
    printf("Updated items after removal:\n");
    for (int i = 0; i < capacity; i++) {
        printWarehouseItem(items[i]);
    }

    // Update the quantity of an item
    updateWarehouseItemQuantity(items, capacity, "Widget A", 120);

    // Print the updated details of the items
    printf("Updated items after quantity update:\n");
    for (int i = 0; i < capacity; i++) {
        printWarehouseItem(items[i]);
    }

    // Calculate the total value of all items
    double totalValue = calculateTotalValue(items, capacity);
    printf("Total value of all items: $%.2f\n", totalValue);

    return 0;
}