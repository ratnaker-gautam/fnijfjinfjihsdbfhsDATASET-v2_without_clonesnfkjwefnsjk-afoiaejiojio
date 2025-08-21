//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products that can be stored in the inventory
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct product {
    char name[50];
    int quantity;
    float price;
} product;

// Define the inventory as an array of products
product inventory[MAX_PRODUCTS];

// Initialize the inventory with some sample products
void initialize_inventory() {
    strcpy(inventory[0].name, "Apple");
    inventory[0].quantity = 100;
    inventory[0].price = 1.00;

    strcpy(inventory[1].name, "Orange");
    inventory[1].quantity = 50;
    inventory[1].price = 0.50;

    strcpy(inventory[2].name, "Banana");
    inventory[2].quantity = 25;
    inventory[2].price = 0.25;
}

// Add a new product to the inventory
void add_product(char *name, int quantity, float price) {
    // Check if the inventory is full
    if (inventory_is_full()) {
        printf("Error: Inventory is full.\n");
        return;
    }

    // Find the first empty slot in the inventory
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].name[0] == '\0') {
            break;
        }
    }

    // Add the new product to the inventory
    strcpy(inventory[i].name, name);
    inventory[i].quantity = quantity;
    inventory[i].price = price;
}

// Remove a product from the inventory
void remove_product(char *name) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // If the product was not found, print an error message
    if (i == MAX_PRODUCTS) {
        printf("Error: Product not found.\n");
        return;
    }

    // Remove the product from the inventory
    inventory[i].name[0] = '\0';
    inventory[i].quantity = 0;
    inventory[i].price = 0.00;
}

// Update the quantity of a product in the inventory
void update_quantity(char *name, int quantity) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // If the product was not found, print an error message
    if (i == MAX_PRODUCTS) {
        printf("Error: Product not found.\n");
        return;
    }

    // Update the quantity of the product
    inventory[i].quantity = quantity;
}

// Update the price of a product in the inventory
void update_price(char *name, float price) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // If the product was not found, print an error message
    if (i == MAX_PRODUCTS) {
        printf("Error: Product not found.\n");
        return;
    }

    // Update the price of the product
    inventory[i].price = price;
}

// Print the inventory to the console
void print_inventory() {
    printf("Inventory:\n");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].name[0] != '\0') {
            printf("  - %s: %d units, $%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
        }
    }
}

// Check if the inventory is full
int inventory_is_full() {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].name[0] == '\0') {
            return 0;
        }
    }
    return 1;
}

// Main function
int main() {
    // Initialize the inventory
    initialize_inventory();

    // Print the inventory
    print_inventory();

    // Add a new product to the inventory
    add_product("Apple", 25, 1.25);

    // Print the inventory
    print_inventory();

    // Remove a product from the inventory
    remove_product("Orange");

    // Print the inventory
    print_inventory();

    // Update the quantity of a product in the inventory
    update_quantity("Apple", 50);

    // Print the inventory
    print_inventory();

    // Update the price of a product in the inventory
    update_price("Banana", 0.30);

    // Print the inventory
    print_inventory();

    return 0;
}