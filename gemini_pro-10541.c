//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products in the warehouse
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct product {
    char name[50];
    int quantity;
    float price;
} product;

// Create an array of products to represent the warehouse
product warehouse[MAX_PRODUCTS];

// Get the number of products in the warehouse
int get_num_products() {
    int num_products = 0;
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (warehouse[i].quantity > 0) {
            num_products++;
        }
    }
    return num_products;
}

// Get the total value of the products in the warehouse
float get_total_value() {
    float total_value = 0;
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        total_value += warehouse[i].quantity * warehouse[i].price;
    }
    return total_value;
}

// Print a report of the products in the warehouse
void print_report() {
    printf("Warehouse Report\n");
    printf("----------------\n");
    printf("Number of products: %d\n", get_num_products());
    printf("Total value: $%.2f\n", get_total_value());
    printf("\n");
    printf("Products:\n");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (warehouse[i].quantity > 0) {
            printf("  - %s (%d units, $%.2f each)\n", warehouse[i].name, warehouse[i].quantity, warehouse[i].price);
        }
    }
    printf("\n");
}

// Add a new product to the warehouse
void add_product(char *name, int quantity, float price) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (warehouse[i].quantity == 0) {
            strcpy(warehouse[i].name, name);
            warehouse[i].quantity = quantity;
            warehouse[i].price = price;
            break;
        }
    }
}

// Remove a product from the warehouse
void remove_product(char *name) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            warehouse[i].quantity = 0;
            break;
        }
    }
}

// Update the quantity of a product in the warehouse
void update_product(char *name, int quantity) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            warehouse[i].quantity = quantity;
            break;
        }
    }
}

// Get the product with the highest quantity
product get_max_product() {
    product max_product = warehouse[0];
    for (int i = 1; i < MAX_PRODUCTS; i++) {
        if (warehouse[i].quantity > max_product.quantity) {
            max_product = warehouse[i];
        }
    }
    return max_product;
}

// Get the product with the lowest quantity
product get_min_product() {
    product min_product = warehouse[0];
    for (int i = 1; i < MAX_PRODUCTS; i++) {
        if (warehouse[i].quantity < min_product.quantity) {
            min_product = warehouse[i];
        }
    }
    return min_product;
}

// Main function
int main() {
    // Add some sample products to the warehouse
    add_product("Apples", 10, 1.00);
    add_product("Bananas", 15, 1.50);
    add_product("Oranges", 20, 2.00);
    add_product("Grapes", 25, 2.50);
    add_product("Watermelons", 30, 3.00);

    // Print a report of the products in the warehouse
    print_report();

    // Get the product with the highest quantity
    product max_product = get_max_product();
    printf("Product with highest quantity: %s (%d units)\n", max_product.name, max_product.quantity);

    // Get the product with the lowest quantity
    product min_product = get_min_product();
    printf("Product with lowest quantity: %s (%d units)\n", min_product.name, min_product.quantity);

    // Update the quantity of a product in the warehouse
    update_product("Apples", 15);

    // Remove a product from the warehouse
    remove_product("Watermelons");

    // Print a report of the products in the warehouse
    print_report();

    return 0;
}