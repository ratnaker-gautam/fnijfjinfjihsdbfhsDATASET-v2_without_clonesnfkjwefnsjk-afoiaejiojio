//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products that can be stored in the inventory.
#define MAX_PRODUCTS 100

// Define the product structure.
typedef struct product {
    int id; // Unique identifier for the product.
    char name[50]; // Name of the product.
    int quantity; // Quantity of the product in stock.
    float price; // Price of the product.
} product;

// Define the inventory structure.
typedef struct inventory {
    int num_products; // Number of products in the inventory.
    product products[MAX_PRODUCTS]; // Array of products in the inventory.
} inventory;

// Create a new product.
product create_product(int id, char *name, int quantity, float price) {
    product p;
    p.id = id;
    strcpy(p.name, name);
    p.quantity = quantity;
    p.price = price;
    return p;
}

// Add a product to the inventory.
void add_product(inventory *inv, product p) {
    if (inv->num_products < MAX_PRODUCTS) {
        inv->products[inv->num_products++] = p;
    } else {
        printf("Error: Inventory is full.\n");
    }
}

// Remove a product from the inventory.
void remove_product(inventory *inv, int id) {
    int i;
    for (i = 0; i < inv->num_products; i++) {
        if (inv->products[i].id == id) {
            inv->products[i] = inv->products[inv->num_products - 1];
            inv->num_products--;
            return;
        }
    }
    printf("Error: Product not found.\n");
}

// Update the quantity of a product in the inventory.
void update_quantity(inventory *inv, int id, int quantity) {
    int i;
    for (i = 0; i < inv->num_products; i++) {
        if (inv->products[i].id == id) {
            inv->products[i].quantity = quantity;
            return;
        }
    }
    printf("Error: Product not found.\n");
}

// Print the inventory.
void print_inventory(inventory *inv) {
    int i;
    printf("Inventory:\n");
    for (i = 0; i < inv->num_products; i++) {
        printf("%d %s %d %.2f\n", inv->products[i].id, inv->products[i].name, inv->products[i].quantity, inv->products[i].price);
    }
}

// Main function.
int main() {
    // Create an inventory.
    inventory inv;
    inv.num_products = 0;

    // Add some products to the inventory.
    add_product(&inv, create_product(1, "Apple", 10, 1.00));
    add_product(&inv, create_product(2, "Orange", 5, 1.50));
    add_product(&inv, create_product(3, "Banana", 15, 2.00));

    // Print the inventory.
    print_inventory(&inv);

    // Remove a product from the inventory.
    remove_product(&inv, 2);

    // Update the quantity of a product in the inventory.
    update_quantity(&inv, 1, 20);

    // Print the inventory again.
    print_inventory(&inv);

    return 0;
}