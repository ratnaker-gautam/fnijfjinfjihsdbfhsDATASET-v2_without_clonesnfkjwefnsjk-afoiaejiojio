//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Maximum number of products in inventory
#define MAX_PRODUCTS 1000

// Structure to represent a single product
typedef struct {
    int product_code;
    char name[51];
    int quantity;
    float price;
} Product;

// Array of products to represent the inventory
Product inventory[MAX_PRODUCTS];

// Current number of products in inventory
int num_products = 0;

// Function to add a new product to inventory
void add_product(Product product) {
    // Check if inventory is full
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    // Add product to inventory
    inventory[num_products++] = product;
}

// Function to remove a product from inventory
void remove_product(int product_code) {
    // Find product by product code
    int index = -1;
    for (int i = 0; i < num_products; i++) {
        if (inventory[i].product_code == product_code) {
            index = i;
            break;
        }
    }

    // Check if product was found
    if (index == -1) {
        printf("Error: Product not found.\n");
        return;
    }

    // Remove product from inventory
    for (int i = index; i < num_products - 1; i++) {
        inventory[i] = inventory[i + 1];
    }

    num_products--;
}

// Function to update the quantity of a product in inventory
void update_quantity(int product_code, int quantity) {
    // Find product by product code
    int index = -1;
    for (int i = 0; i < num_products; i++) {
        if (inventory[i].product_code == product_code) {
            index = i;
            break;
        }
    }

    // Check if product was found
    if (index == -1) {
        printf("Error: Product not found.\n");
        return;
    }

    // Update quantity
    inventory[index].quantity = quantity;
}

// Function to search for a product by name
Product* search_product(char* name) {
    // Iterate through inventory
    for (int i = 0; i < num_products; i++) {
        // Compare product name to search term
        if (strcmp(inventory[i].name, name) == 0) {
            // Return pointer to product
            return &inventory[i];
        }
    }

    // Product not found
    return NULL;
}

// Function to print the inventory
void print_inventory() {
    // Iterate through inventory
    for (int i = 0; i < num_products; i++) {
        // Print product details
        printf("Product Code: %d\n", inventory[i].product_code);
        printf("Name: %s\n", inventory[i].name);
        printf("Quantity: %d\n", inventory[i].quantity);
        printf("Price: %.2f\n\n", inventory[i].price);
    }
}

// Main function
int main() {
    // Initialize inventory
    num_products = 0;

    // Add some products to inventory
    Product product1 = {1001, "Apple", 10, 2.50};
    add_product(product1);
    Product product2 = {1002, "Banana", 20, 3.00};
    add_product(product2);
    Product product3 = {1003, "Orange", 30, 3.50};
    add_product(product3);

    // Print inventory
    printf("Initial inventory:\n");
    print_inventory();

    // Remove a product from inventory
    printf("\nRemoving product with code 1002:\n");
    remove_product(1002);

    // Update quantity of a product
    printf("\nUpdating quantity of product with code 1001 to 15:\n");
    update_quantity(1001, 15);

    // Search for a product by name
    Product* product_found = search_product("Orange");
    if (product_found != NULL) {
        printf("\nProduct found:\n");
        printf("Product Code: %d\n", product_found->product_code);
        printf("Name: %s\n", product_found->name);
        printf("Quantity: %d\n", product_found->quantity);
        printf("Price: %.2f\n\n", product_found->price);
    } else {
        printf("\nProduct not found.\n");
    }

    // Print updated inventory
    printf("Updated inventory:\n");
    print_inventory();

    return 0;
}