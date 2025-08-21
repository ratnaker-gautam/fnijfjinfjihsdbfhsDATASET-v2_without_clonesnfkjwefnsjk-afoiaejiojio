//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

// Define the product structure
typedef struct product {
    char name[50];
    int quantity;
    float price;
} product;

// Create an array of products
product products[MAX_PRODUCTS];

// Initialize the product array
void initialize_products() {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        strcpy(products[i].name, "");
        products[i].quantity = 0;
        products[i].price = 0.0;
    }
}

// Add a product to the array
void add_product(char *name, int quantity, float price) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, "") == 0) {
            strcpy(products[i].name, name);
            products[i].quantity = quantity;
            products[i].price = price;
            break;
        }
    }
}

// Remove a product from the array
void remove_product(char *name) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, name) == 0) {
            strcpy(products[i].name, "");
            products[i].quantity = 0;
            products[i].price = 0.0;
            break;
        }
    }
}

// Update the quantity of a product
void update_product_quantity(char *name, int quantity) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            break;
        }
    }
}

// Update the price of a product
void update_product_price(char *name, float price) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].price = price;
            break;
        }
    }
}

// Print the product array
void print_products() {
    printf("Products:\n");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, "") != 0) {
            printf("%s %d %f\n", products[i].name, products[i].quantity, products[i].price);
        }
    }
}

// Main function
int main() {
    // Initialize the product array
    initialize_products();

    // Add some products to the array
    add_product("Apple", 10, 1.0);
    add_product("Banana", 20, 2.0);
    add_product("Orange", 30, 3.0);

    // Print the product array
    print_products();

    // Remove a product from the array
    remove_product("Banana");

    // Update the quantity of a product
    update_product_quantity("Apple", 20);

    // Update the price of a product
    update_product_price("Orange", 4.0);

    // Print the product array
    print_products();

    return 0;
}