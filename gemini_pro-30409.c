//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products and warehouses
#define MAX_PRODUCTS 100
#define MAX_WAREHOUSES 10

// Define the product structure
typedef struct product {
    int id;
    char *name;
    int quantity;
    float price;
} product;

// Define the warehouse structure
typedef struct warehouse {
    int id;
    char *name;
    product products[MAX_PRODUCTS];
    int num_products;
} warehouse;

// Create an array of products
product products[MAX_PRODUCTS];

// Create an array of warehouses
warehouse warehouses[MAX_WAREHOUSES];

// Initialize the products and warehouses
void initialize_products() {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        products[i].id = i + 1;
        products[i].name = malloc(100);
        sprintf(products[i].name, "Product %d", i + 1);
        products[i].quantity = rand() % 100;
        products[i].price = rand() % 1000;
    }
}

void initialize_warehouses() {
    for (int i = 0; i < MAX_WAREHOUSES; i++) {
        warehouses[i].id = i + 1;
        warehouses[i].name = malloc(100);
        sprintf(warehouses[i].name, "Warehouse %d", i + 1);
        warehouses[i].num_products = 0;
    }
}

// Add a product to a warehouse
void add_product_to_warehouse(int warehouse_id, int product_id, int quantity) {
    warehouse *warehouse = &warehouses[warehouse_id - 1];
    product *product = &products[product_id - 1];

    warehouse->products[warehouse->num_products] = *product;
    warehouse->products[warehouse->num_products].quantity = quantity;
    warehouse->num_products++;
}

// Remove a product from a warehouse
void remove_product_from_warehouse(int warehouse_id, int product_id, int quantity) {
    warehouse *warehouse = &warehouses[warehouse_id - 1];

    for (int i = 0; i < warehouse->num_products; i++) {
        if (warehouse->products[i].id == product_id) {
            warehouse->products[i].quantity -= quantity;
            if (warehouse->products[i].quantity == 0) {
                for (int j = i; j < warehouse->num_products - 1; j++) {
                    warehouse->products[j] = warehouse->products[j + 1];
                }
                warehouse->num_products--;
            }
            break;
        }
    }
}

// Print the products in a warehouse
void print_products_in_warehouse(int warehouse_id) {
    warehouse *warehouse = &warehouses[warehouse_id - 1];

    printf("Products in warehouse %d:\n", warehouse->id);
    for (int i = 0; i < warehouse->num_products; i++) {
        printf("%d. %s (x%d)\n", i + 1, warehouse->products[i].name, warehouse->products[i].quantity);
    }
}

// Main function
int main() {
    // Initialize the products and warehouses
    initialize_products();
    initialize_warehouses();

    // Add some products to the warehouses
    add_product_to_warehouse(1, 1, 10);
    add_product_to_warehouse(1, 2, 20);
    add_product_to_warehouse(2, 1, 30);
    add_product_to_warehouse(2, 3, 40);

    // Print the products in each warehouse
    for (int i = 0; i < MAX_WAREHOUSES; i++) {
        print_products_in_warehouse(i + 1);
    }

    // Remove some products from the warehouses
    remove_product_from_warehouse(1, 1, 5);
    remove_product_from_warehouse(2, 3, 10);

    // Print the products in each warehouse
    for (int i = 0; i < MAX_WAREHOUSES; i++) {
        print_products_in_warehouse(i + 1);
    }

    return 0;
}