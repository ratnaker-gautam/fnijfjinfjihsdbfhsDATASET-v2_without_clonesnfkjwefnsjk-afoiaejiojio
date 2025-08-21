//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: active
/*
 * Product Inventory System
 *
 * This program allows users to add, remove, and view products in an inventory system.
 *
 * Usage:
 * 1. Add a product:
 *    add <product_name> <quantity>
 *    Example: add "Apple" 5
 * 2. Remove a product:
 *    remove <product_name> <quantity>
 *    Example: remove "Apple" 2
 * 3. View all products:
 *    view
 * 4. Quit:
 *    quit
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 20

// Product structure
typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} Product;

// Inventory structure
typedef struct {
    Product products[MAX_PRODUCTS];
    int num_products;
} Inventory;

// Add product to inventory
void add_product(Inventory* inventory, char* name, int quantity) {
    // Check if inventory is full
    if (inventory->num_products == MAX_PRODUCTS) {
        printf("Inventory is full.\n");
        return;
    }

    // Add product to inventory
    strcpy(inventory->products[inventory->num_products].name, name);
    inventory->products[inventory->num_products].quantity = quantity;
    inventory->num_products++;
}

// Remove product from inventory
void remove_product(Inventory* inventory, char* name, int quantity) {
    // Check if product exists
    int product_index = -1;
    for (int i = 0; i < inventory->num_products; i++) {
        if (strcmp(inventory->products[i].name, name) == 0) {
            product_index = i;
            break;
        }
    }
    if (product_index == -1) {
        printf("Product not found.\n");
        return;
    }

    // Check if quantity is available
    if (inventory->products[product_index].quantity < quantity) {
        printf("Quantity not available.\n");
        return;
    }

    // Remove product from inventory
    inventory->products[product_index].quantity -= quantity;
}

// View all products in inventory
void view_products(Inventory* inventory) {
    printf("Products in inventory:\n");
    for (int i = 0; i < inventory->num_products; i++) {
        printf("%s: %d\n", inventory->products[i].name, inventory->products[i].quantity);
    }
}

// Main function
int main() {
    // Initialize inventory
    Inventory inventory = {0};

    // Add products to inventory
    add_product(&inventory, "Apple", 5);
    add_product(&inventory, "Banana", 10);
    add_product(&inventory, "Orange", 20);

    // Remove products from inventory
    remove_product(&inventory, "Apple", 2);
    remove_product(&inventory, "Banana", 5);

    // View products in inventory
    view_products(&inventory);

    return 0;
}