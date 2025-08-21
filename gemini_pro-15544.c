//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: Ada Lovelace
/* Ada Lovelace's Warehouse Management System */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store a product
typedef struct Product {
    char name[50];
    int quantity;
} Product;

// Structure to store a warehouse
typedef struct Warehouse {
    char name[50];
    Product products[100];
    int num_products;
} Warehouse;

// Function to create a new product
Product create_product(char *name, int quantity) {
    Product product;
    strcpy(product.name, name);
    product.quantity = quantity;
    return product;
}

// Function to create a new warehouse
Warehouse create_warehouse(char *name) {
    Warehouse warehouse;
    strcpy(warehouse.name, name);
    warehouse.num_products = 0;
    return warehouse;
}

// Function to add a product to a warehouse
void add_product(Warehouse *warehouse, Product product) {
    warehouse->products[warehouse->num_products] = product;
    warehouse->num_products++;
}

// Function to remove a product from a warehouse
void remove_product(Warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i] = warehouse->products[warehouse->num_products - 1];
            warehouse->num_products--;
            break;
        }
    }
}

// Function to get the quantity of a product in a warehouse
int get_quantity(Warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            return warehouse->products[i].quantity;
        }
    }
    return 0;
}

// Function to print the contents of a warehouse
void print_warehouse(Warehouse warehouse) {
    int i;
    printf("Warehouse: %s\n", warehouse.name);
    for (i = 0; i < warehouse.num_products; i++) {
        printf("  %s: %d\n", warehouse.products[i].name, warehouse.products[i].quantity);
    }
}

// Main function
int main() {
    // Create a new warehouse
    Warehouse warehouse = create_warehouse("Warehouse 1");

    // Add some products to the warehouse
    add_product(&warehouse, create_product("Product 1", 10));
    add_product(&warehouse, create_product("Product 2", 20));
    add_product(&warehouse, create_product("Product 3", 30));

    // Print the contents of the warehouse
    print_warehouse(warehouse);

    // Remove a product from the warehouse
    remove_product(&warehouse, "Product 2");

    // Print the contents of the warehouse again
    print_warehouse(warehouse);

    return 0;
}