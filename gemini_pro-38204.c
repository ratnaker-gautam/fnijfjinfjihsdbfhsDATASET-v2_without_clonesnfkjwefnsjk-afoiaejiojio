//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to represent a product in the warehouse.
typedef struct product {
    char name[100];
    int quantity;
    double price;
} product;

// Define a maximum size for the warehouse.
#define MAX_PRODUCTS 100

// Create an array of products to represent the warehouse.
product warehouse[MAX_PRODUCTS];

// Initialize the warehouse with some sample products.
void initialize_warehouse() {
    strcpy(warehouse[0].name, "Apples");
    warehouse[0].quantity = 100;
    warehouse[0].price = 1.00;

    strcpy(warehouse[1].name, "Oranges");
    warehouse[1].quantity = 50;
    warehouse[1].price = 1.50;

    strcpy(warehouse[2].name, "Bananas");
    warehouse[2].quantity = 25;
    warehouse[2].price = 2.00;
}

// Add a product to the warehouse.
void add_product(char *name, int quantity, double price) {
    // Find the first empty slot in the warehouse.
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (warehouse[i].quantity == 0) {
            break;
        }
    }

    // If there is no empty slot, the warehouse is full.
    if (i == MAX_PRODUCTS) {
        printf("The warehouse is full.\n");
        return;
    }

    // Add the product to the warehouse.
    strcpy(warehouse[i].name, name);
    warehouse[i].quantity = quantity;
    warehouse[i].price = price;
}

// Remove a product from the warehouse.
void remove_product(char *name) {
    // Find the index of the product in the warehouse.
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            break;
        }
    }

    // If the product is not found, it is not in the warehouse.
    if (i == MAX_PRODUCTS) {
        printf("The product %s is not in the warehouse.\n", name);
        return;
    }

    // Remove the product from the warehouse.
    warehouse[i].quantity = 0;
}

// Print the contents of the warehouse.
void print_warehouse() {
    printf("Warehouse contents:\n");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (warehouse[i].quantity > 0) {
            printf("%s (%d units, $%f)\n", warehouse[i].name, warehouse[i].quantity, warehouse[i].price);
        }
    }
}

// Main function.
int main() {
    // Initialize the warehouse.
    initialize_warehouse();

    // Add some products to the warehouse.
    add_product("Apples", 20, 1.25);
    add_product("Oranges", 10, 1.75);

    // Remove a product from the warehouse.
    remove_product("Bananas");

    // Print the contents of the warehouse.
    print_warehouse();

    return 0;
}