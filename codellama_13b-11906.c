//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: dynamic
/*
 * Product Inventory System
 *
 * This program demonstrates a basic inventory system in C.
 *
 * It allows the user to add, remove, and list products, as well as
 * view the current inventory.
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products
#define MAX_PRODUCTS 100

// Define the structure for a product
struct product {
    char name[30];
    int quantity;
    double price;
};

// Define an array of products
struct product products[MAX_PRODUCTS];

// Define the number of products in the inventory
int num_products = 0;

// Function to add a product to the inventory
void add_product(char* name, int quantity, double price) {
    // Check if the inventory is full
    if (num_products == MAX_PRODUCTS) {
        printf("Inventory is full. Cannot add more products.\n");
        return;
    }

    // Add the product to the inventory
    strcpy(products[num_products].name, name);
    products[num_products].quantity = quantity;
    products[num_products].price = price;

    // Increment the number of products
    num_products++;
}

// Function to remove a product from the inventory
void remove_product(int index) {
    // Check if the index is valid
    if (index < 0 || index >= num_products) {
        printf("Invalid index. Cannot remove product.\n");
        return;
    }

    // Remove the product from the inventory
    for (int i = index; i < num_products - 1; i++) {
        products[i] = products[i + 1];
    }

    // Decrement the number of products
    num_products--;
}

// Function to list the products in the inventory
void list_products() {
    printf("Inventory: \n");
    for (int i = 0; i < num_products; i++) {
        printf("  %s (%d, $%.2f)\n", products[i].name, products[i].quantity, products[i].price);
    }
}

int main() {
    // Add some products to the inventory
    add_product("Apple", 10, 0.5);
    add_product("Banana", 20, 0.25);
    add_product("Orange", 30, 0.35);

    // Remove a product from the inventory
    remove_product(1);

    // List the products in the inventory
    list_products();

    return 0;
}