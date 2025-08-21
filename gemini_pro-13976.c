//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products in the inventory
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct product {
    int id;                 // The unique ID of the product
    char name[50];          // The name of the product
    float price;            // The price of the product
    int quantity;           // The quantity of the product in stock
} product;

// Declare the array of products
product inventory[MAX_PRODUCTS];

// Declare the number of products in the inventory
int num_products = 0;

// Function to add a new product to the inventory
void add_product(product new_product) {
    // Check if the inventory is full
    if (num_products == MAX_PRODUCTS) {
        printf("The inventory is full. Cannot add any more products.\n");
        return;
    }

    // Add the new product to the inventory
    inventory[num_products] = new_product;
    num_products++;
}

// Function to remove a product from the inventory
void remove_product(int product_id) {
    // Find the index of the product in the inventory
    int index = -1;
    for (int i = 0; i < num_products; i++) {
        if (inventory[i].id == product_id) {
            index = i;
            break;
        }
    }

    // Check if the product was found
    if (index == -1) {
        printf("Product not found.\n");
        return;
    }

    // Remove the product from the inventory
    for (int i = index; i < num_products - 1; i++) {
        inventory[i] = inventory[i + 1];
    }
    num_products--;
}

// Function to update the quantity of a product in the inventory
void update_product_quantity(int product_id, int new_quantity) {
    // Find the index of the product in the inventory
    int index = -1;
    for (int i = 0; i < num_products; i++) {
        if (inventory[i].id == product_id) {
            index = i;
            break;
        }
    }

    // Check if the product was found
    if (index == -1) {
        printf("Product not found.\n");
        return;
    }

    // Update the quantity of the product
    inventory[index].quantity = new_quantity;
}

// Function to print the inventory
void print_inventory() {
    printf("Inventory:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d %s %.2f %d\n", inventory[i].id, inventory[i].name, inventory[i].price, inventory[i].quantity);
    }
}

// Main function
int main() {
    // Initialize the inventory
    product product1 = {1, "Apple", 1.0, 10};
    product product2 = {2, "Orange", 2.0, 5};
    product product3 = {3, "Banana", 3.0, 15};
    add_product(product1);
    add_product(product2);
    add_product(product3);

    // Print the inventory
    printf("Initial inventory:\n");
    print_inventory();

    // Add a new product to the inventory
    product product4 = {4, "Grape", 4.0, 12};
    add_product(product4);

    // Print the inventory
    printf("Inventory after adding a new product:\n");
    print_inventory();

    // Remove a product from the inventory
    remove_product(2);

    // Print the inventory
    printf("Inventory after removing a product:\n");
    print_inventory();

    // Update the quantity of a product in the inventory
    update_product_quantity(1, 15);

    // Print the inventory
    printf("Inventory after updating the quantity of a product:\n");
    print_inventory();

    return 0;
}