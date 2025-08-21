//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: Linus Torvalds
/*
 * Linus Torvalds' unique C Product Inventory System example program
 *
 * This program is a simple implementation of a product inventory system
 * that allows users to add, remove, and search for products in a
 * database.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

// Struct to represent a product
typedef struct {
    char name[50];
    int quantity;
} product;

// Struct to represent the inventory
typedef struct {
    product products[MAX_PRODUCTS];
    int num_products;
} inventory;

// Function to add a product to the inventory
void add_product(inventory *inv, char *name, int quantity) {
    // Check if the inventory is full
    if (inv->num_products == MAX_PRODUCTS) {
        printf("Inventory is full. Cannot add more products.\n");
        return;
    }

    // Add the product to the inventory
    strcpy(inv->products[inv->num_products].name, name);
    inv->products[inv->num_products].quantity = quantity;
    inv->num_products++;
}

// Function to remove a product from the inventory
void remove_product(inventory *inv, char *name) {
    // Check if the product exists in the inventory
    int index = find_product(inv, name);
    if (index == -1) {
        printf("Product not found in inventory.\n");
        return;
    }

    // Remove the product from the inventory
    for (int i = index; i < inv->num_products - 1; i++) {
        inv->products[i] = inv->products[i + 1];
    }
    inv->num_products--;
}

// Function to search for a product in the inventory
int find_product(inventory *inv, char *name) {
    // Loop through the products in the inventory
    for (int i = 0; i < inv->num_products; i++) {
        // Check if the current product matches the search name
        if (strcmp(inv->products[i].name, name) == 0) {
            return i;
        }
    }

    // Product not found
    return -1;
}

// Function to print the inventory
void print_inventory(inventory *inv) {
    // Loop through the products in the inventory
    for (int i = 0; i < inv->num_products; i++) {
        // Print the product name and quantity
        printf("%s: %d\n", inv->products[i].name, inv->products[i].quantity);
    }
}

int main() {
    // Create an inventory with 3 products
    inventory inv;
    inv.num_products = 3;
    strcpy(inv.products[0].name, "Apple");
    inv.products[0].quantity = 10;
    strcpy(inv.products[1].name, "Banana");
    inv.products[1].quantity = 5;
    strcpy(inv.products[2].name, "Orange");
    inv.products[2].quantity = 3;

    // Add a new product to the inventory
    add_product(&inv, "Grapes", 7);

    // Remove a product from the inventory
    remove_product(&inv, "Banana");

    // Search for a product in the inventory
    int index = find_product(&inv, "Orange");
    if (index != -1) {
        printf("Found product at index %d\n", index);
    }

    // Print the inventory
    print_inventory(&inv);

    return 0;
}