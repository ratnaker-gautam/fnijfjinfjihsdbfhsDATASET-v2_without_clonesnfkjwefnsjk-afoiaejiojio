//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products in the inventory
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct product {
    char name[50];
    int quantity;
    float price;
} product;

// Define the inventory as an array of products
product inventory[MAX_PRODUCTS];

// Define the number of products in the inventory
int num_products = 0;

// Add a product to the inventory
void add_product(char *name, int quantity, float price) {
    // Check if the inventory is full
    if (num_products == MAX_PRODUCTS) {
        printf("Error: The inventory is full.\n");
        return;
    }

    // Copy the product information into the inventory
    strcpy(inventory[num_products].name, name);
    inventory[num_products].quantity = quantity;
    inventory[num_products].price = price;

    // Increment the number of products in the inventory
    num_products++;
}

// Remove a product from the inventory
void remove_product(char *name) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // Check if the product was found
    if (i == num_products) {
        printf("Error: The product was not found.\n");
        return;
    }

    // Remove the product from the inventory
    for (i = i + 1; i < num_products; i++) {
        inventory[i - 1] = inventory[i];
    }

    // Decrement the number of products in the inventory
    num_products--;
}

// Update the quantity of a product in the inventory
void update_quantity(char *name, int quantity) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // Check if the product was found
    if (i == num_products) {
        printf("Error: The product was not found.\n");
        return;
    }

    // Update the quantity of the product
    inventory[i].quantity = quantity;
}

// Print the inventory
void print_inventory() {
    // Print the header
    printf("%-50s%-10s%-10s\n", "Name", "Quantity", "Price");

    // Print the products
    int i;
    for (i = 0; i < num_products; i++) {
        printf("%-50s%-10d%-10.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

// Get the total value of the inventory
float get_total_value() {
    // Calculate the total value of the inventory
    float total_value = 0.0;
    int i;
    for (i = 0; i < num_products; i++) {
        total_value += inventory[i].quantity * inventory[i].price;
    }

    // Return the total value of the inventory
    return total_value;
}

// Main function
int main() {
    // Add some products to the inventory
    add_product("Apple", 10, 1.0);
    add_product("Orange", 20, 2.0);
    add_product("Banana", 30, 3.0);

    // Print the inventory
    print_inventory();

    // Get the total value of the inventory
    float total_value = get_total_value();
    printf("Total value of the inventory: $%.2f\n", total_value);

    // Remove a product from the inventory
    remove_product("Orange");

    // Update the quantity of a product in the inventory
    update_quantity("Apple", 20);

    // Print the inventory again
    print_inventory();

    // Get the total value of the inventory again
    total_value = get_total_value();
    printf("Total value of the inventory: $%.2f\n", total_value);

    return 0;
}