//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

// Define the structure of a warehouse
typedef struct {
    int id;
    char name[50];
    int capacity;
    int current_stock;
} Warehouse;

// Define the structure of a product
typedef struct {
    int id;
    char name[50];
    int quantity;
} Product;

// Function to add a product to the warehouse
void add_product(Warehouse *warehouse, Product *product) {
    if (warehouse->current_stock + product->quantity <= warehouse->capacity) {
        warehouse->current_stock += product->quantity;
        printf("Product added successfully!\n");
    } else {
        printf("Insufficient space in the warehouse.\n");
    }
}

// Function to remove a product from the warehouse
void remove_product(Warehouse *warehouse, Product *product) {
    if (warehouse->current_stock >= product->quantity) {
        warehouse->current_stock -= product->quantity;
        printf("Product removed successfully!\n");
    } else {
        printf("Insufficient quantity of the product in the warehouse.\n");
    }
}

// Function to display the current stock of the warehouse
void display_stock(Warehouse *warehouse) {
    printf("Current stock: %d\n", warehouse->current_stock);
}

int main() {
    // Initialize the warehouse
    Warehouse warehouse = {1, "Main Warehouse", 1000, 0};

    // Initialize the products
    Product product1 = {1, "Product A", 50};
    Product product2 = {2, "Product B", 100};

    // Add the products to the warehouse
    add_product(&warehouse, &product1);
    add_product(&warehouse, &product2);

    // Display the current stock of the warehouse
    display_stock(&warehouse);

    // Remove a product from the warehouse
    remove_product(&warehouse, &product1);

    // Display the current stock of the warehouse
    display_stock(&warehouse);

    return 0;
}