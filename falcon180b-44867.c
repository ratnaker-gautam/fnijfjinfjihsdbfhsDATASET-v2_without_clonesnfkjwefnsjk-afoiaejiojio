//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products in inventory
#define MAX_PRODUCTS 100

// Define the structure for a product in inventory
typedef struct {
    char name[50];
    int quantity;
    double price;
} Product;

// Declare the global inventory array
Product inventory[MAX_PRODUCTS];

// Declare the current number of products in inventory
int num_products = 0;

// Function to add a product to inventory
void add_product(char* name, int quantity, double price) {
    // Check if there is space in inventory
    if (num_products >= MAX_PRODUCTS) {
        printf("Inventory is full. Cannot add product.\n");
        return;
    }

    // Add the new product to inventory
    strcpy(inventory[num_products].name, name);
    inventory[num_products].quantity = quantity;
    inventory[num_products].price = price;

    // Increment the number of products in inventory
    num_products++;
}

// Function to remove a product from inventory
void remove_product(char* name) {
    // Search for the product in inventory
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            // Remove the product from inventory
            memmove(&inventory[i], &inventory[i+1], sizeof(Product) * (num_products - i - 1));

            // Decrement the number of products in inventory
            num_products--;

            // Print a message indicating the product was removed
            printf("Product '%s' removed from inventory.\n", name);
            return;
        }
    }

    // Print a message indicating the product was not found
    printf("Product '%s' not found in inventory.\n", name);
}

// Function to display the current inventory
void display_inventory() {
    printf("Current inventory:\n");
    printf("-----------------\n");
    printf("Name\t\tQuantity\tPrice\n");
    printf("-----------------\n");

    int i;
    for (i = 0; i < num_products; i++) {
        printf("%s\t\t%d\t\t$%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

// Main function
int main() {
    // Initialize the inventory with some sample data
    add_product("Widget A", 100, 5.99);
    add_product("Widget B", 50, 7.99);
    add_product("Widget C", 25, 9.99);

    // Display the current inventory
    display_inventory();

    // Remove a product from inventory
    remove_product("Widget B");

    // Display the updated inventory
    display_inventory();

    return 0;
}