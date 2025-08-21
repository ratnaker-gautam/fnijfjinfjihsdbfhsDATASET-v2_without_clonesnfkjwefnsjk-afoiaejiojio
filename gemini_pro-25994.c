//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products that can be stored in the inventory
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} product_t;

// Define the inventory as an array of products
product_t inventory[MAX_PRODUCTS];

// Initialize the inventory with some sample products
void initialize_inventory() {
    strcpy(inventory[0].name, "Apple");
    inventory[0].id = 1;
    inventory[0].quantity = 10;
    inventory[0].price = 1.00;

    strcpy(inventory[1].name, "Orange");
    inventory[1].id = 2;
    inventory[1].quantity = 20;
    inventory[1].price = 1.50;

    strcpy(inventory[2].name, "Banana");
    inventory[2].id = 3;
    inventory[2].quantity = 30;
    inventory[2].price = 2.00;
}

// Add a new product to the inventory
void add_product(product_t product) {
    // Check if the inventory is full
    if (get_num_products() >= MAX_PRODUCTS) {
        printf("Error: The inventory is full.\n");
        return;
    }

    // Find the first empty slot in the inventory
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].id == 0) {
            break;
        }
    }

    // Add the product to the inventory
    inventory[i] = product;
}

// Remove a product from the inventory
void remove_product(int id) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].id == id) {
            break;
        }
    }

    // Check if the product was found
    if (i == MAX_PRODUCTS) {
        printf("Error: The product was not found.\n");
        return;
    }

    // Remove the product from the inventory
    inventory[i].id = 0;
    strcpy(inventory[i].name, "");
    inventory[i].quantity = 0;
    inventory[i].price = 0.00;
}

// Update the quantity of a product in the inventory
void update_quantity(int id, int quantity) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].id == id) {
            break;
        }
    }

    // Check if the product was found
    if (i == MAX_PRODUCTS) {
        printf("Error: The product was not found.\n");
        return;
    }

    // Update the quantity of the product
    inventory[i].quantity = quantity;
}

// Get the total value of the inventory
float get_total_value() {
    float total_value = 0.00;

    for (int i = 0; i < MAX_PRODUCTS; i++) {
        total_value += inventory[i].quantity * inventory[i].price;
    }

    return total_value;
}

// Print the inventory
void print_inventory() {
    printf("Inventory:\n");

    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].id != 0) {
            printf("%d %s %d %f\n", inventory[i].id, inventory[i].name, inventory[i].quantity, inventory[i].price);
        }
    }
}

// Get the number of products in the inventory
int get_num_products() {
    int num_products = 0;

    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].id != 0) {
            num_products++;
        }
    }

    return num_products;
}

// Main function
int main() {
    // Initialize the inventory
    initialize_inventory();

    // Add a new product to the inventory
    product_t product;
    strcpy(product.name, "Apple");
    product.id = 4;
    product.quantity = 40;
    product.price = 1.25;
    add_product(product);

    // Remove a product from the inventory
    remove_product(2);

    // Update the quantity of a product in the inventory
    update_quantity(1, 50);

    // Get the total value of the inventory
    float total_value = get_total_value();

    // Print the inventory
    print_inventory();

    // Print the total value of the inventory
    printf("Total value: %f\n", total_value);

    return 0;
}