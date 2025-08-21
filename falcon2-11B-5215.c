//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure to represent a product
struct Product {
    char name[50];
    int quantity;
    double price;
};

// Define the structure to represent a warehouse
struct Warehouse {
    int id;
    char name[50];
    int capacity;
    int current_quantity;
};

// Function to add a new product to the warehouse
void add_product(struct Warehouse* warehouse, struct Product* product) {
    if (warehouse->current_quantity + product->quantity > warehouse->capacity) {
        printf("Not enough space in the warehouse!\n");
        return;
    } else {
        warehouse->current_quantity += product->quantity;
        printf("Product '%s' added to warehouse '%s' with quantity %d.\n",
               product->name, warehouse->name, product->quantity);
    }
}

// Function to remove a product from the warehouse
void remove_product(struct Warehouse* warehouse, struct Product* product) {
    if (product->quantity == 0) {
        printf("Product not found in the warehouse.\n");
        return;
    } else {
        warehouse->current_quantity -= product->quantity;
        printf("Product '%s' removed from warehouse '%s' with quantity %d.\n",
               product->name, warehouse->name, product->quantity);
    }
}

// Function to display the inventory of the warehouse
void display_inventory(struct Warehouse* warehouse) {
    printf("Inventory of warehouse '%s':\n", warehouse->name);
    printf("-----------------------------\n");
    printf("Product      Quantity\n");
    printf("-----------------------------\n");
    for (int i = 0; i < warehouse->current_quantity; i++) {
        printf("%-20s %4d\n", "Product", i+1);
    }
    printf("-----------------------------\n");
}

int main() {
    // Create a new warehouse
    struct Warehouse warehouse = {
        1,
        "Warehouse A",
        100,
        50
    };

    // Add a product to the warehouse
    struct Product product = {
        "Product A",
        10,
        100
    };
    add_product(&warehouse, &product);

    // Remove a product from the warehouse
    struct Product product2 = {
        "Product B",
        5,
        200
    };
    remove_product(&warehouse, &product2);

    // Display the inventory of the warehouse
    display_inventory(&warehouse);

    return 0;
}