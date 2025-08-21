//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products in the inventory
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct {
    int product_id;
    char product_name[50];
    int quantity;
    float price;
} product;

// Define the inventory array
product inventory[MAX_PRODUCTS];

// Define the current number of products in the inventory
int num_products = 0;

// Function to add a product to the inventory
void add_product(int product_id, char *product_name, int quantity, float price) {
    // Check if the inventory is full
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    // Create a new product
    product new_product;
    new_product.product_id = product_id;
    strcpy(new_product.product_name, product_name);
    new_product.quantity = quantity;
    new_product.price = price;

    // Add the new product to the inventory
    inventory[num_products++] = new_product;
}

// Function to remove a product from the inventory
void remove_product(int product_id) {
    // Find the index of the product to be removed
    int index = -1;
    for (int i = 0; i < num_products; i++) {
        if (inventory[i].product_id == product_id) {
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
void update_quantity(int product_id, int quantity) {
    // Find the index of the product to be updated
    int index = -1;
    for (int i = 0; i < num_products; i++) {
        if (inventory[i].product_id == product_id) {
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
    printf("Product Inventory:\n");
    printf("------------------\n");
    printf("Product ID\tProduct Name\tQuantity\tPrice\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d\t\t%s\t\t%d\t\t%.2f\n", inventory[i].product_id, inventory[i].product_name, inventory[i].quantity, inventory[i].price);
    }
}

// Main function
int main() {
    // Add some products to the inventory
    add_product(1, "Apple", 10, 1.00);
    add_product(2, "Orange", 15, 1.50);
    add_product(3, "Banana", 20, 2.00);
    add_product(4, "Grape", 25, 2.50);
    add_product(5, "Strawberry", 30, 3.00);

    // Print the inventory
    print_inventory();

    // Remove a product from the inventory
    remove_product(3);

    // Update the quantity of a product in the inventory
    update_quantity(2, 20);

    // Print the inventory again
    print_inventory();

    return 0;
}