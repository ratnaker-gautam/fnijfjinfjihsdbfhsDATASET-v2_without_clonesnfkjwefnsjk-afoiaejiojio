//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: Linus Torvalds
// Linus Torvalds C Product Inventory System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the product structure
struct product {
    int id;
    char name[50];
    float price;
    int quantity;
};

// Define the inventory structure
struct inventory {
    int total_products;
    struct product products[100];
};

// Function to add a product to the inventory
void add_product(struct inventory *inv, struct product product) {
    inv->products[inv->total_products++] = product;
}

// Function to remove a product from the inventory
void remove_product(struct inventory *inv, int id) {
    for (int i = 0; i < inv->total_products; i++) {
        if (inv->products[i].id == id) {
            inv->products[i] = inv->products[--inv->total_products];
            break;
        }
    }
}

// Function to search for a product in the inventory
struct product* search_product(struct inventory *inv, int id) {
    for (int i = 0; i < inv->total_products; i++) {
        if (inv->products[i].id == id) {
            return &inv->products[i];
        }
    }
    return NULL;
}

// Function to update the quantity of a product
void update_quantity(struct inventory *inv, int id, int quantity) {
    for (int i = 0; i < inv->total_products; i++) {
        if (inv->products[i].id == id) {
            inv->products[i].quantity += quantity;
            break;
        }
    }
}

// Function to print the inventory
void print_inventory(struct inventory *inv) {
    for (int i = 0; i < inv->total_products; i++) {
        printf("%d\t%s\t%.2f\t%d\n", inv->products[i].id, inv->products[i].name, inv->products[i].price, inv->products[i].quantity);
    }
}

int main() {
    // Initialize the inventory
    struct inventory inv;
    inv.total_products = 0;

    // Add some products to the inventory
    struct product product1 = {1, "Apple", 0.50, 10};
    struct product product2 = {2, "Orange", 0.25, 5};
    struct product product3 = {3, "Banana", 0.30, 7};
    add_product(&inv, product1);
    add_product(&inv, product2);
    add_product(&inv, product3);

    // Remove a product from the inventory
    remove_product(&inv, 2);

    // Search for a product in the inventory
    struct product* product = search_product(&inv, 3);
    if (product != NULL) {
        printf("Product found: %d\t%s\t%.2f\t%d\n", product->id, product->name, product->price, product->quantity);
    } else {
        printf("Product not found\n");
    }

    // Update the quantity of a product
    update_quantity(&inv, 1, 5);

    // Print the inventory
    print_inventory(&inv);

    return 0;
}