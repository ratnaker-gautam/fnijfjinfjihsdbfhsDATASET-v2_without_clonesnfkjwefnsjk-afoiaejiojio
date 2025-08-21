//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products that can be stored in the inventory
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

// Define the inventory as an array of products
Product inventory[MAX_PRODUCTS];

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
    // Find an empty slot in the inventory
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].name[0] == '\0') {
            break;
        }
    }

    // If there is no empty slot, return an error
    if (i == MAX_PRODUCTS) {
        printf("Error: Inventory is full.\n");
        return;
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

    // If the product is not found, return an error
    if (i == MAX_PRODUCTS) {
        printf("Error: Product not found.\n");
        return;
    }

    // Remove the product from the inventory
    inventory[i].name[0] = '\0';
    inventory[i].quantity = 0;
    inventory[i].price = 0.0;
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

    // If the product is not found, return an error
    if (i == MAX_PRODUCTS) {
        printf("Error: Product not found.\n");
        return;
    }

    // Update the quantity of the product
    inventory[i].quantity = quantity;
}

// Print the inventory
void print_inventory() {
    printf("Inventory:\n");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].name[0] != '\0') {
            printf("%s: %d @ $%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
        }
    }
}

// Get a product from the inventory
Product *get_product(char *name) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // If the product is not found, return NULL
    if (i == MAX_PRODUCTS) {
        return NULL;
    }

    // Return the product
    return &inventory[i];
}

// Main function
int main() {
    // Initialize the inventory
    initialize_inventory();

    // Add a new product to the inventory
    add_product("Apple", 100, 1.00);

    // Remove a product from the inventory
    remove_product("Orange");

    // Update the quantity of a product in the inventory
    update_quantity("Apple", 50);

    // Print the inventory
    print_inventory();

    // Get a product from the inventory
    Product *apple = get_product("Apple");

    // Print the product
    printf("Apple: %d @ $%.2f\n", apple->quantity, apple->price);

    return 0;
}