//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of products the system can handle
#define MAX_PRODUCTS 100

// Define the structure for a product
typedef struct {
    char name[50];
    int quantity;
    double price;
} Product;

// Declare global variables for the product inventory
Product products[MAX_PRODUCTS];
int num_products;

// Function to add a new product to the inventory
void add_product(char* name, int quantity, double price) {
    // Check if there is space in the inventory
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    // Add the new product to the end of the inventory
    strcpy(products[num_products].name, name);
    products[num_products].quantity = quantity;
    products[num_products].price = price;

    // Increment the number of products in the inventory
    num_products++;

    printf("Product added successfully.\n");
}

// Function to remove a product from the inventory
void remove_product(char* name) {
    // Search for the product in the inventory
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            // Remove the product from the inventory
            int j;
            for (j = i; j < num_products - 1; j++) {
                strcpy(products[j].name, products[j + 1].name);
                products[j].quantity = products[j + 1].quantity;
                products[j].price = products[j + 1].price;
            }

            // Decrement the number of products in the inventory
            num_products--;

            printf("Product removed successfully.\n");
            return;
        }
    }

    // Product not found in the inventory
    printf("Error: Product not found.\n");
}

// Function to display the current inventory
void display_inventory() {
    printf("Product Inventory:\n");
    printf("--------------------\n");

    int i;
    for (i = 0; i < num_products; i++) {
        printf("%-20s %10d $%.2f\n", products[i].name, products[i].quantity, products[i].price);
    }
}

// Main function for the product inventory system
int main() {
    // Initialize the inventory
    num_products = 0;

    // Example usage of the inventory system
    add_product("Apple", 100, 0.99);
    add_product("Banana", 50, 0.49);
    display_inventory();
    remove_product("Banana");
    display_inventory();

    return 0;
}