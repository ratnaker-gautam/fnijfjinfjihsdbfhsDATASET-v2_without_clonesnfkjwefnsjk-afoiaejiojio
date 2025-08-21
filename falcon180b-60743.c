//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define maximum warehouse capacity
#define MAX_WAREHOUSE_CAPACITY 1000

// Define structure for warehouse item
typedef struct {
    char name[50];
    int quantity;
    float price;
} WarehouseItem;

// Function to add item to warehouse
void addItemToWarehouse(WarehouseItem* warehouse, int capacity, int size, char* name, int quantity, float price) {
    if (warehouse->quantity + quantity <= capacity) {
        strcpy(warehouse->name, name);
        warehouse->quantity += quantity;
        warehouse->price = price;
    } else {
        printf("Error: Insufficient warehouse capacity.\n");
    }
}

// Function to remove item from warehouse
void removeItemFromWarehouse(WarehouseItem* warehouse, int quantity) {
    if (warehouse->quantity >= quantity) {
        warehouse->quantity -= quantity;
    } else {
        printf("Error: Insufficient item quantity.\n");
    }
}

// Function to display warehouse inventory
void displayWarehouseInventory(WarehouseItem* warehouse) {
    printf("Warehouse Inventory:\n");
    printf("--------------------\n");
    printf("Item Name: %s\n", warehouse->name);
    printf("Quantity: %d\n", warehouse->quantity);
    printf("Price: $%.2f\n", warehouse->price);
}

int main() {
    // Initialize warehouse item
    WarehouseItem warehouse = { "Neon Dream", 0, 0.0 };

    // Add item to warehouse
    addItemToWarehouse(&warehouse, MAX_WAREHOUSE_CAPACITY, 50, "Cyberpunk Jacket", 100, 250.00);

    // Display warehouse inventory
    displayWarehouseInventory(&warehouse);

    // Remove item from warehouse
    removeItemFromWarehouse(&warehouse, 10);

    // Display updated warehouse inventory
    displayWarehouseInventory(&warehouse);

    return 0;
}