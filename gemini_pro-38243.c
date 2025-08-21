//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products
#define MAX_PRODUCTS 100

// Define the product structure
typedef struct product {
    char name[50];
    int quantity;
    float price;
} product;

// Define the inventory array
product inventory[MAX_PRODUCTS];

// Define the number of products in the inventory
int num_products = 0;

// Function to add a product to the inventory
void add_product(char *name, int quantity, float price) {
    // Check if the inventory is full
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    // Copy the product name into the inventory
    strcpy(inventory[num_products].name, name);

    // Set the product quantity
    inventory[num_products].quantity = quantity;

    // Set the product price
    inventory[num_products].price = price;

    // Increment the number of products in the inventory
    num_products++;
}

// Function to remove a product from the inventory
void remove_product(char *name) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // Check if the product was found
    if (i >= num_products) {
        printf("Error: Product not found.\n");
        return;
    }

    // Shift the products down to fill the gap
    for (i++; i < num_products; i++) {
        inventory[i - 1] = inventory[i];
    }

    // Decrement the number of products in the inventory
    num_products--;
}

// Function to print the inventory
void print_inventory() {
    // Print the header
    printf("%-50s %-10s %-10s\n", "Name", "Quantity", "Price");

    // Print the products
    int i;
    for (i = 0; i < num_products; i++) {
        printf("%-50s %-10d %-10.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

// Function to get the total value of the inventory
float get_total_value() {
    // Calculate the total value
    float total_value = 0;
    int i;
    for (i = 0; i < num_products; i++) {
        total_value += inventory[i].quantity * inventory[i].price;
    }

    // Return the total value
    return total_value;
}

// Main function
int main() {
    // Add some products to the inventory
    add_product("Apple", 10, 0.50);
    add_product("Orange", 15, 0.75);
    add_product("Banana", 20, 1.00);
    add_product("Grape", 25, 1.25);
    add_product("Pear", 30, 1.50);

    // Print the inventory
    printf("Inventory:\n");
    print_inventory();

    // Get the total value of the inventory
    float total_value = get_total_value();

    // Print the total value
    printf("Total value: $%.2f\n", total_value);

    // Remove a product from the inventory
    remove_product("Apple");

    // Print the inventory
    printf("Inventory:\n");
    print_inventory();

    // Get the total value of the inventory
    total_value = get_total_value();

    // Print the total value
    printf("Total value: $%.2f\n", total_value);

    return 0;
}