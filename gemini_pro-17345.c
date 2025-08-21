//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct {
    char name[100];
    int quantity;
    float price;
} product;

// Function to add a product to the inventory
void add_product(product *inventory, int *num_products, char *name, int quantity, float price) {
    // Check if the inventory is full
    if (*num_products >= MAX_PRODUCTS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    // Copy the product details into the inventory
    strcpy(inventory[*num_products].name, name);
    inventory[*num_products].quantity = quantity;
    inventory[*num_products].price = price;

    // Increment the number of products in the inventory
    (*num_products)++;
}

// Function to remove a product from the inventory
void remove_product(product *inventory, int *num_products, char *name) {
    // Find the index of the product in the inventory
    int index = -1;
    for (int i = 0; i < *num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // Check if the product was not found
    if (index == -1) {
        printf("Error: Product not found.\n");
        return;
    }

    // Shift the products after the removed product to the left
    for (int i = index; i < *num_products - 1; i++) {
        inventory[i] = inventory[i + 1];
    }

    // Decrement the number of products in the inventory
    (*num_products)--;
}

// Function to print the inventory
void print_inventory(product *inventory, int num_products) {
    // Print the header
    printf("Inventory:\n");
    printf("%-20s%-10s%-10s\n", "Name", "Quantity", "Price");

    // Print the products
    for (int i = 0; i < num_products; i++) {
        printf("%-20s%-10d%-10.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

// Function to search for a product in the inventory
int search_product(product *inventory, int num_products, char *name) {
    // Find the index of the product in the inventory
    for (int i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            return i;
        }
    }

    // Return -1 if the product was not found
    return -1;
}

// Main function
int main() {
    // Create the inventory
    product inventory[MAX_PRODUCTS];

    // Initialize the number of products in the inventory
    int num_products = 0;

    // Add some products to the inventory
    add_product(inventory, &num_products, "Apple", 10, 1.0);
    add_product(inventory, &num_products, "Orange", 5, 1.5);
    add_product(inventory, &num_products, "Banana", 15, 2.0);

    // Print the inventory
    print_inventory(inventory, num_products);

    // Remove a product from the inventory
    remove_product(inventory, &num_products, "Orange");

    // Print the inventory again
    print_inventory(inventory, num_products);

    // Search for a product in the inventory
    int index = search_product(inventory, num_products, "Banana");

    // Check if the product was found
    if (index != -1) {
        printf("Product found: %s\n", inventory[index].name);
    } else {
        printf("Product not found.\n");
    }

    return 0;
}