//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the product structure
typedef struct product {
    char name[50];
    int quantity;
    float price;
} product;

// Define the inventory structure
typedef struct inventory {
    product products[100];
    int num_products;
} inventory;

// Function to create a new product
product create_product(char *name, int quantity, float price) {
    product new_product;
    strcpy(new_product.name, name);
    new_product.quantity = quantity;
    new_product.price = price;
    return new_product;
}

// Function to add a product to the inventory
void add_product(inventory *inv, product product) {
    inv->products[inv->num_products] = product;
    inv->num_products++;
}

// Function to remove a product from the inventory
void remove_product(inventory *inv, char *name) {
    int i;
    for (i = 0; i < inv->num_products; i++) {
        if (strcmp(inv->products[i].name, name) == 0) {
            inv->num_products--;
            inv->products[i] = inv->products[inv->num_products];
            break;
        }
    }
}

// Function to update the quantity of a product in the inventory
void update_quantity(inventory *inv, char *name, int quantity) {
    int i;
    for (i = 0; i < inv->num_products; i++) {
        if (strcmp(inv->products[i].name, name) == 0) {
            inv->products[i].quantity = quantity;
            break;
        }
    }
}

// Function to print the inventory
void print_inventory(inventory *inv) {
    int i;
    for (i = 0; i < inv->num_products; i++) {
        printf("Product: %s, Quantity: %d, Price: %.2f\n", inv->products[i].name, inv->products[i].quantity, inv->products[i].price);
    }
}

// Main function
int main() {
    // Create a new inventory
    inventory inv;
    inv.num_products = 0;

    // Add some products to the inventory
    add_product(&inv, create_product("Apple", 10, 1.0));
    add_product(&inv, create_product("Orange", 15, 1.5));
    add_product(&inv, create_product("Banana", 20, 2.0));

    // Print the inventory
    printf("Initial inventory:\n");
    print_inventory(&inv);

    // Remove a product from the inventory
    remove_product(&inv, "Orange");

    // Update the quantity of a product in the inventory
    update_quantity(&inv, "Apple", 15);

    // Print the updated inventory
    printf("\nUpdated inventory:\n");
    print_inventory(&inv);

    return 0;
}