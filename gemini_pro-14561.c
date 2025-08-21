//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products and warehouses
#define MAX_PRODUCTS 100
#define MAX_WAREHOUSES 10

// Define the product structure
typedef struct product {
    char name[50];
    int quantity;
    float price;
} product;

// Define the warehouse structure
typedef struct warehouse {
    char name[50];
    product products[MAX_PRODUCTS];
    int num_products;
} warehouse;

// Create an array of products and warehouses
product products[MAX_PRODUCTS];
warehouse warehouses[MAX_WAREHOUSES];

// Initialize the products and warehouses
void init_products() {
    strcpy(products[0].name, "Product 1");
    products[0].quantity = 10;
    products[0].price = 10.0;

    strcpy(products[1].name, "Product 2");
    products[1].quantity = 20;
    products[1].price = 20.0;

    strcpy(products[2].name, "Product 3");
    products[2].quantity = 30;
    products[2].price = 30.0;
}

void init_warehouses() {
    strcpy(warehouses[0].name, "Warehouse 1");
    warehouses[0].num_products = 0;

    strcpy(warehouses[1].name, "Warehouse 2");
    warehouses[1].num_products = 0;

    strcpy(warehouses[2].name, "Warehouse 3");
    warehouses[2].num_products = 0;
}

// Add a product to a warehouse
void add_product(char *warehouse_name, char *product_name, int quantity) {
    // Find the warehouse by name
    int warehouse_index = -1;
    for (int i = 0; i < MAX_WAREHOUSES; i++) {
        if (strcmp(warehouses[i].name, warehouse_name) == 0) {
            warehouse_index = i;
            break;
        }
    }

    // If the warehouse was not found, return
    if (warehouse_index == -1) {
        printf("Warehouse %s not found\n", warehouse_name);
        return;
    }

    // Find the product by name
    int product_index = -1;
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, product_name) == 0) {
            product_index = i;
            break;
        }
    }

    // If the product was not found, return
    if (product_index == -1) {
        printf("Product %s not found\n", product_name);
        return;
    }

    // Add the product to the warehouse
    warehouses[warehouse_index].products[warehouses[warehouse_index].num_products] = products[product_index];
    warehouses[warehouse_index].products[warehouses[warehouse_index].num_products].quantity += quantity;
    warehouses[warehouse_index].num_products++;
}

// Print the inventory of a warehouse
void print_inventory(char *warehouse_name) {
    // Find the warehouse by name
    int warehouse_index = -1;
    for (int i = 0; i < MAX_WAREHOUSES; i++) {
        if (strcmp(warehouses[i].name, warehouse_name) == 0) {
            warehouse_index = i;
            break;
        }
    }

    // If the warehouse was not found, return
    if (warehouse_index == -1) {
        printf("Warehouse %s not found\n", warehouse_name);
        return;
    }

    // Print the warehouse name
    printf("Inventory of warehouse %s:\n", warehouses[warehouse_index].name);

    // Print the products in the warehouse
    for (int i = 0; i < warehouses[warehouse_index].num_products; i++) {
        printf("%s: %d units, $%.2f each\n", warehouses[warehouse_index].products[i].name, warehouses[warehouse_index].products[i].quantity, warehouses[warehouse_index].products[i].price);
    }
}

// Main function
int main() {
    // Initialize the products and warehouses
    init_products();
    init_warehouses();

    // Add some products to the warehouses
    add_product("Warehouse 1", "Product 1", 10);
    add_product("Warehouse 1", "Product 2", 20);
    add_product("Warehouse 2", "Product 3", 30);

    // Print the inventory of each warehouse
    print_inventory("Warehouse 1");
    print_inventory("Warehouse 2");

    return 0;
}