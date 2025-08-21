//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products in the inventory
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct {
    char name[50];
    int quantity;
    float price;
} product;

// Define the inventory of products
product inventory[MAX_PRODUCTS];

// Initialize the inventory with some sample products
void initialize_inventory() {
    strcpy(inventory[0].name, "Apple");
    inventory[0].quantity = 100;
    inventory[0].price = 1.0;

    strcpy(inventory[1].name, "Orange");
    inventory[1].quantity = 50;
    inventory[1].price = 1.5;

    strcpy(inventory[2].name, "Banana");
    inventory[2].quantity = 25;
    inventory[2].price = 2.0;
}

// Add a new product to the inventory
void add_product(char *name, int quantity, float price) {
    // Check if the inventory is full
    if (inventory[MAX_PRODUCTS - 1].name[0] != '\0') {
        printf("The inventory is full. Cannot add new product.\n");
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

    // Check if the product was found
    if (i == MAX_PRODUCTS) {
        printf("The product was not found in the inventory.\n");
        return;
    }

    // Remove the product from the inventory
    inventory[i].name[0] = '\0';
    inventory[i].quantity = 0;
    inventory[i].price = 0.0;
}

// Update the quantity of a product in the inventory
void update_product_quantity(char *name, int quantity) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // Check if the product was found
    if (i == MAX_PRODUCTS) {
        printf("The product was not found in the inventory.\n");
        return;
    }

    // Update the quantity of the product
    inventory[i].quantity = quantity;
}

// Update the price of a product in the inventory
void update_product_price(char *name, float price) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // Check if the product was found
    if (i == MAX_PRODUCTS) {
        printf("The product was not found in the inventory.\n");
        return;
    }

    // Update the price of the product
    inventory[i].price = price;
}

// Print the inventory
void print_inventory() {
    printf("Product Inventory:\n");
    printf("--------------------\n");
    printf("Name\tQuantity\tPrice\n");
    printf("----\t--------\t-----\n");

    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].name[0] != '\0') {
            printf("%s\t%d\t%f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
        }
    }
}

// Main function
int main() {
    // Initialize the inventory
    initialize_inventory();

    // Add a new product to the inventory
    add_product("Apple", 100, 1.0);

    // Remove a product from the inventory
    remove_product("Orange");

    // Update the quantity of a product in the inventory
    update_product_quantity("Apple", 50);

    // Update the price of a product in the inventory
    update_product_price("Apple", 1.5);

    // Print the inventory
    print_inventory();

    return 0;
}