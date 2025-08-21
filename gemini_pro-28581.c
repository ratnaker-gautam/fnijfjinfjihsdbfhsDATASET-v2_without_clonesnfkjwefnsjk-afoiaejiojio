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

// Define an array of products to represent the inventory
product inventory[MAX_PRODUCTS];

// Initialize the inventory with some sample products
void initialize_inventory() {
    strcpy(inventory[0].name, "Apple");
    inventory[0].quantity = 10;
    inventory[0].price = 1.00;

    strcpy(inventory[1].name, "Orange");
    inventory[1].quantity = 15;
    inventory[1].price = 1.25;

    strcpy(inventory[2].name, "Banana");
    inventory[2].quantity = 20;
    inventory[2].price = 1.50;
}

// Add a new product to the inventory
void add_product(char *name, int quantity, float price) {
    // Check if there is room in the inventory for a new product
    if (inventory_is_full()) {
        printf("Error: The inventory is full. Cannot add new product.\n");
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
        printf("Error: The product %s was not found in the inventory.\n", name);
        return;
    }

    // Remove the product from the inventory
    inventory[i].name[0] = '\0';
    inventory[i].quantity = 0;
    inventory[i].price = 0.00;
}

// Print the inventory to the console
void print_inventory() {
    // Print the header
    printf("Inventory:\n");
    printf("---------------------------------------------------------------------\n");
    printf("| %-20s | %-10s | %-10s | %-10s |\n", "Name", "Quantity", "Price", "Total Value");
    printf("---------------------------------------------------------------------\n");

    // Print each product in the inventory
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].name[0] != '\0') {
            printf("| %-20s | %-10d | %-10.2f | %-10.2f |\n", inventory[i].name, inventory[i].quantity, inventory[i].price, inventory[i].quantity * inventory[i].price);
        }
    }

    // Print the footer
    printf("---------------------------------------------------------------------\n");
}

// Check if the inventory is full
int inventory_is_full() {
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].name[0] == '\0') {
            return 0;
        }
    }

    return 1;
}

// Get the total value of the inventory
float get_total_value() {
    float total = 0.00;

    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].name[0] != '\0') {
            total += inventory[i].quantity * inventory[i].price;
        }
    }

    return total;
}

// Main function
int main() {
    // Initialize the inventory
    initialize_inventory();

    // Print the inventory
    print_inventory();

    // Add a new product to the inventory
    add_product("Grape", 12, 1.75);

    // Print the inventory
    print_inventory();

    // Remove a product from the inventory
    remove_product("Apple");

    // Print the inventory
    print_inventory();

    // Get the total value of the inventory
    float total_value = get_total_value();
    printf("Total value of the inventory: $%.2f\n", total_value);

    return 0;
}