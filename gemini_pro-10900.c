//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products in the inventory
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct product {
    int id;
    char name[50];
    float price;
    int quantity;
} product;

// Define the structure of the inventory
typedef struct inventory {
    product products[MAX_PRODUCTS];
    int num_products;
} inventory;

// Function to initialize the inventory
void init_inventory(inventory *inv) {
    inv->num_products = 0;
}

// Function to add a product to the inventory
void add_product(inventory *inv, product p) {
    if (inv->num_products < MAX_PRODUCTS) {
        inv->products[inv->num_products++] = p;
    } else {
        printf("Error: Inventory is full!\n");
    }
}

// Function to remove a product from the inventory
void remove_product(inventory *inv, int id) {
    int i;

    for (i = 0; i < inv->num_products; i++) {
        if (inv->products[i].id == id) {
            // Shift the remaining products down one position
            for (int j = i; j < inv->num_products - 1; j++) {
                inv->products[j] = inv->products[j + 1];
            }

            // Decrement the number of products in the inventory
            inv->num_products--;

            break;
        }
    }
}

// Function to search for a product in the inventory
product *search_product(inventory *inv, int id) {
    int i;

    for (i = 0; i < inv->num_products; i++) {
        if (inv->products[i].id == id) {
            return &inv->products[i];
        }
    }

    return NULL;
}

// Function to print the inventory
void print_inventory(inventory *inv) {
    int i;

    printf("Inventory:\n");
    for (i = 0; i < inv->num_products; i++) {
        printf("ID: %d, Name: %s, Price: %.2f, Quantity: %d\n",
            inv->products[i].id, inv->products[i].name, inv->products[i].price, inv->products[i].quantity);
    }
}

// Main function
int main() {
    // Initialize the inventory
    inventory inv;
    init_inventory(&inv);

    // Add some products to the inventory
    product p1 = {1, "Apple", 1.00, 10};
    add_product(&inv, p1);
    product p2 = {2, "Banana", 2.00, 15};
    add_product(&inv, p2);
    product p3 = {3, "Orange", 3.00, 20};
    add_product(&inv, p3);

    // Print the inventory
    print_inventory(&inv);

    // Search for a product in the inventory
    product *p = search_product(&inv, 2);
    if (p != NULL) {
        printf("Product found: %s\n", p->name);
    } else {
        printf("Product not found!\n");
    }

    // Remove a product from the inventory
    remove_product(&inv, 1);

    // Print the inventory
    print_inventory(&inv);

    return 0;
}