//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products
#define MAX_PRODUCTS 100

// Define the product structure
typedef struct product {
    char name[50];
    int quantity;
    float price;
} product;

// Create an array of products
product products[MAX_PRODUCTS];

// Initialize the product inventory system
void init_inventory() {
    // Set all products to empty
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        strcpy(products[i].name, "");
        products[i].quantity = 0;
        products[i].price = 0.0;
    }
}

// Add a product to the inventory
void add_product(char *name, int quantity, float price) {
    // Find an empty slot in the inventory
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, "") == 0) {
            break;
        }
    }

    // If there is no empty slot, print an error message
    if (i == MAX_PRODUCTS) {
        printf("Error: product inventory is full.\n");
        return;
    }

    // Add the product to the inventory
    strcpy(products[i].name, name);
    products[i].quantity = quantity;
    products[i].price = price;
}

// Remove a product from the inventory
void remove_product(char *name) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, name) == 0) {
            break;
        }
    }

    // If the product is not found, print an error message
    if (i == MAX_PRODUCTS) {
        printf("Error: product not found.\n");
        return;
    }

    // Remove the product from the inventory
    strcpy(products[i].name, "");
    products[i].quantity = 0;
    products[i].price = 0.0;
}

// Update the quantity of a product in the inventory
void update_product(char *name, int quantity) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, name) == 0) {
            break;
        }
    }

    // If the product is not found, print an error message
    if (i == MAX_PRODUCTS) {
        printf("Error: product not found.\n");
        return;
    }

    // Update the quantity of the product
    products[i].quantity = quantity;
}

// Print the product inventory
void print_inventory() {
    // Print the header
    printf("Product Inventory\n");
    printf("----------------------------\n");
    printf("Name\tQuantity\tPrice\n");

    // Print the products
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, "") != 0) {
            printf("%s\t%d\t%.2f\n", products[i].name, products[i].quantity, products[i].price);
        }
    }
}

// Main function
int main() {
    // Initialize the product inventory system
    init_inventory();

    // Add some products to the inventory
    add_product("Apple", 100, 1.0);
    add_product("Banana", 50, 0.5);
    add_product("Orange", 25, 0.75);

    // Print the product inventory
    print_inventory();

    // Remove a product from the inventory
    remove_product("Banana");

    // Update the quantity of a product in the inventory
    update_product("Apple", 75);

    // Print the product inventory
    print_inventory();

    return 0;
}