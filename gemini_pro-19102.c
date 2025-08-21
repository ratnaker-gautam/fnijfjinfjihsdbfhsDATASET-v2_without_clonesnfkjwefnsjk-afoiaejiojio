//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: intelligent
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
} product;

// Define the inventory as an array of products
product inventory[MAX_PRODUCTS];

// Define the current number of products in the inventory
int num_products = 0;

// Function to add a new product to the inventory
void add_product(char *name, int quantity, float price) {
    // Check if the inventory is full
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    // Copy the product information into the inventory
    strcpy(inventory[num_products].name, name);
    inventory[num_products].quantity = quantity;
    inventory[num_products].price = price;

    // Increment the number of products in the inventory
    num_products++;
}

// Function to remove a product from the inventory
void remove_product(char *name) {
    // Find the index of the product in the inventory
    int index = -1;
    for (int i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // Check if the product was found
    if (index == -1) {
        printf("Error: Product not found.\n");
        return;
    }

    // Remove the product from the inventory
    for (int i = index; i < num_products - 1; i++) {
        inventory[i] = inventory[i + 1];
    }

    // Decrement the number of products in the inventory
    num_products--;
}

// Function to update the quantity of a product in the inventory
void update_quantity(char *name, int quantity) {
    // Find the index of the product in the inventory
    int index = -1;
    for (int i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // Check if the product was found
    if (index == -1) {
        printf("Error: Product not found.\n");
        return;
    }

    // Update the quantity of the product
    inventory[index].quantity = quantity;
}

// Function to print the inventory
void print_inventory() {
    printf("Inventory:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s %d %.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

// Main function
int main() {
    // Add some products to the inventory
    add_product("Apple", 100, 1.00);
    add_product("Orange", 50, 1.50);
    add_product("Banana", 25, 2.00);

    // Print the inventory
    print_inventory();

    // Remove a product from the inventory
    remove_product("Orange");

    // Print the inventory
    print_inventory();

    // Update the quantity of a product in the inventory
    update_quantity("Apple", 75);

    // Print the inventory
    print_inventory();

    return 0;
}