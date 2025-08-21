//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products that can be stored in the inventory
#define MAX_PRODUCTS 100

// Define the structure for a product
typedef struct {
    char name[50];
    char description[100];
    int quantity;
    double price;
} Product;

// Initialize the inventory with empty products
Product inventory[MAX_PRODUCTS];
int num_products = 0;

// Function to add a product to the inventory
void add_product(Product* product) {
    // Check if there is space in the inventory
    if (num_products >= MAX_PRODUCTS) {
        printf("Inventory is full. Cannot add product.\n");
        return;
    }

    // Copy the product data into the inventory
    strcpy(inventory[num_products].name, product->name);
    strcpy(inventory[num_products].description, product->description);
    inventory[num_products].quantity = product->quantity;
    inventory[num_products].price = product->price;

    // Increment the number of products in the inventory
    num_products++;
}

// Function to remove a product from the inventory
void remove_product(char* name) {
    // Search for the product in the inventory
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            // Remove the product from the inventory
            memmove(&inventory[i], &inventory[i+1], sizeof(Product) * (num_products - i - 1));
            num_products--;
            break;
        }
    }
}

// Function to update the quantity of a product in the inventory
void update_quantity(char* name, int quantity) {
    // Search for the product in the inventory
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            // Update the quantity of the product
            inventory[i].quantity = quantity;
            break;
        }
    }
}

// Function to display the inventory
void display_inventory() {
    printf("Inventory:\n");
    printf("--------------------\n");
    printf("Name        Description        Quantity        Price\n");
    printf("--------------------\n");

    int i;
    for (i = 0; i < num_products; i++) {
        printf("%-20s %-40s %10d $%.2f\n", inventory[i].name, inventory[i].description, inventory[i].quantity, inventory[i].price);
    }
}

// Main function
int main() {
    // Initialize the inventory with some products
    Product product1 = {"Sherlock Holmes Book", "A collection of Sherlock Holmes stories.", 10, 25.99};
    Product product2 = {"Deerstalker Hat", "A hat worn by Sherlock Holmes.", 5, 19.99};
    add_product(&product1);
    add_product(&product2);

    // Display the inventory
    display_inventory();

    // Remove a product from the inventory
    remove_product("Sherlock Holmes Book");

    // Display the updated inventory
    display_inventory();

    // Update the quantity of a product in the inventory
    update_quantity("Deerstalker Hat", 3);

    // Display the updated inventory
    display_inventory();

    return 0;
}