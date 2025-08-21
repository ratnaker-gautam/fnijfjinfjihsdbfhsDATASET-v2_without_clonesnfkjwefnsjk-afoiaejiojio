//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: rigorous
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
} Product;

// Define the inventory as an array of products
Product inventory[MAX_PRODUCTS];

// Define the current number of products in the inventory
int num_products = 0;

// Function to add a product to the inventory
void add_product(int id, char *name, int quantity, float price) {
    // Check if the inventory is full
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    // Find the first empty slot in the inventory
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].id == 0) {
            break;
        }
    }

    // If there is no empty slot, then return
    if (i == MAX_PRODUCTS) {
        printf("Error: No empty slot in inventory.\n");
        return;
    }

    // Add the product to the inventory
    inventory[i].id = id;
    strcpy(inventory[i].name, name);
    inventory[i].quantity = quantity;
    inventory[i].price = price;

    // Increment the number of products in the inventory
    num_products++;
}

// Function to remove a product from the inventory
void remove_product(int id) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].id == id) {
            break;
        }
    }

    // If the product is not found, then return
    if (i == MAX_PRODUCTS) {
        printf("Error: Product not found.\n");
        return;
    }

    // Remove the product from the inventory
    inventory[i].id = 0;
    strcpy(inventory[i].name, "");
    inventory[i].quantity = 0;
    inventory[i].price = 0.0;

    // Decrement the number of products in the inventory
    num_products--;
}

// Function to update the quantity of a product in the inventory
void update_product(int id, int quantity) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].id == id) {
            break;
        }
    }

    // If the product is not found, then return
    if (i == MAX_PRODUCTS) {
        printf("Error: Product not found.\n");
        return;
    }

    // Update the quantity of the product
    inventory[i].quantity = quantity;
}

// Function to print the inventory
void print_inventory() {
    printf("Inventory:\n");
    printf("--------------------------------------------------------------------------------\n");
    printf("| ID | Name | Quantity | Price |\n");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].id != 0) {
            printf("| %d | %s | %d | %.2f |\n", inventory[i].id, inventory[i].name, inventory[i].quantity, inventory[i].price);
        }
    }
    printf("--------------------------------------------------------------------------------\n");
}

int main() {
    // Add some products to the inventory
    add_product(1, "Apple", 10, 1.00);
    add_product(2, "Orange", 15, 1.25);
    add_product(3, "Banana", 20, 1.50);

    // Print the inventory
    print_inventory();

    // Remove a product from the inventory
    remove_product(2);

    // Print the inventory
    print_inventory();

    // Update the quantity of a product in the inventory
    update_product(1, 15);

    // Print the inventory
    print_inventory();

    return 0;
}