//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: configurable
/*
 * Product Inventory System
 *
 * This program allows you to manage a list of products and their inventory levels.
 * It supports adding, removing, and updating products, as well as managing the inventory levels of each product.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products that can be stored in the inventory
#define MAX_PRODUCTS 100

// Define a structure to represent a product
typedef struct {
    char name[256];
    int quantity;
} Product;

// Define a structure to represent the inventory
typedef struct {
    Product products[MAX_PRODUCTS];
    int num_products;
} Inventory;

// Function to add a product to the inventory
void add_product(Inventory* inventory, const char* name, int quantity) {
    // Check if the inventory is full
    if (inventory->num_products >= MAX_PRODUCTS) {
        printf("Inventory is full.\n");
        return;
    }

    // Add the product to the inventory
    Product product;
    strcpy(product.name, name);
    product.quantity = quantity;
    inventory->products[inventory->num_products++] = product;
}

// Function to remove a product from the inventory
void remove_product(Inventory* inventory, const char* name) {
    // Check if the product is in the inventory
    int index = -1;
    for (int i = 0; i < inventory->num_products; i++) {
        if (strcmp(inventory->products[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Product not found.\n");
        return;
    }

    // Remove the product from the inventory
    for (int i = index; i < inventory->num_products - 1; i++) {
        inventory->products[i] = inventory->products[i + 1];
    }
    inventory->num_products--;
}

// Function to update the inventory of a product
void update_inventory(Inventory* inventory, const char* name, int quantity) {
    // Check if the product is in the inventory
    int index = -1;
    for (int i = 0; i < inventory->num_products; i++) {
        if (strcmp(inventory->products[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Product not found.\n");
        return;
    }

    // Update the inventory of the product
    inventory->products[index].quantity = quantity;
}

// Function to print the inventory
void print_inventory(Inventory* inventory) {
    printf("Inventory:\n");
    for (int i = 0; i < inventory->num_products; i++) {
        printf("%s: %d\n", inventory->products[i].name, inventory->products[i].quantity);
    }
}

int main() {
    // Initialize the inventory
    Inventory inventory;
    inventory.num_products = 0;

    // Add some products to the inventory
    add_product(&inventory, "Apple", 10);
    add_product(&inventory, "Banana", 20);
    add_product(&inventory, "Orange", 30);

    // Remove a product from the inventory
    remove_product(&inventory, "Banana");

    // Update the inventory of a product
    update_inventory(&inventory, "Apple", 15);

    // Print the inventory
    print_inventory(&inventory);

    return 0;
}