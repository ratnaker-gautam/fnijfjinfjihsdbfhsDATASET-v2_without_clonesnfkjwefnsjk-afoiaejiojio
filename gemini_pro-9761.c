//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products and warehouses
#define MAX_PRODUCTS 100
#define MAX_WAREHOUSES 10

// Define the product structure
typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} Product;

// Define the warehouse structure
typedef struct {
    int id;
    char name[50];
    int capacity;
    Product products[MAX_PRODUCTS];
} Warehouse;

// Create an array of products
Product products[MAX_PRODUCTS] = {
    {1, "Apple", 10, 1.00},
    {2, "Orange", 20, 2.00},
    {3, "Banana", 30, 3.00},
    {4, "Grape", 40, 4.00},
    {5, "Strawberry", 50, 5.00}
};

// Create an array of warehouses
Warehouse warehouses[MAX_WAREHOUSES] = {
    {1, "Warehouse 1", 100, {}},
    {2, "Warehouse 2", 200, {}},
    {3, "Warehouse 3", 300, {}}
};

// Function to add a product to a warehouse
void add_product(int warehouse_id, int product_id, int quantity) {
    // Find the warehouse by ID
    for (int i = 0; i < MAX_WAREHOUSES; i++) {
        if (warehouses[i].id == warehouse_id) {
            // Find the product by ID
            for (int j = 0; j < MAX_PRODUCTS; j++) {
                if (products[j].id == product_id) {
                    // Add the product to the warehouse
                    warehouses[i].products[j].quantity += quantity;
                    printf("Added %d units of %s to Warehouse %d.\n", quantity, products[j].name, warehouse_id);
                    return;
                }
            }
        }
    }

    // If the warehouse or product was not found, print an error message
    printf("Error: Warehouse or product not found.\n");
}

// Function to remove a product from a warehouse
void remove_product(int warehouse_id, int product_id, int quantity) {
    // Find the warehouse by ID
    for (int i = 0; i < MAX_WAREHOUSES; i++) {
        if (warehouses[i].id == warehouse_id) {
            // Find the product by ID
            for (int j = 0; j < MAX_PRODUCTS; j++) {
                if (products[j].id == product_id) {
                    // Remove the product from the warehouse
                    warehouses[i].products[j].quantity -= quantity;
                    printf("Removed %d units of %s from Warehouse %d.\n", quantity, products[j].name, warehouse_id);
                    return;
                }
            }
        }
    }

    // If the warehouse or product was not found, print an error message
    printf("Error: Warehouse or product not found.\n");
}

// Function to print the inventory of a warehouse
void print_inventory(int warehouse_id) {
    // Find the warehouse by ID
    for (int i = 0; i < MAX_WAREHOUSES; i++) {
        if (warehouses[i].id == warehouse_id) {
            // Print the warehouse name
            printf("Inventory of Warehouse %d:\n", warehouse_id);

            // Print the products in the warehouse
            for (int j = 0; j < MAX_PRODUCTS; j++) {
                if (warehouses[i].products[j].quantity > 0) {
                    printf(" - %s: %d units\n", products[j].name, warehouses[i].products[j].quantity);
                }
            }

            return;
        }
    }

    // If the warehouse was not found, print an error message
    printf("Error: Warehouse not found.\n");
}

// Main function
int main() {
    // Add some products to the warehouses
    add_product(1, 1, 10);
    add_product(1, 2, 20);
    add_product(2, 3, 30);
    add_product(2, 4, 40);
    add_product(3, 5, 50);

    // Print the inventory of each warehouse
    printf("Inventory of all warehouses:\n");
    for (int i = 0; i < MAX_WAREHOUSES; i++) {
        print_inventory(warehouses[i].id);
    }

    return 0;
}