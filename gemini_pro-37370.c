//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Product structure
typedef struct Product {
    int id;
    char *name;
    int quantity;
    float price;
} Product;

// Inventory array
Product inventory[100];

// Inventory size
int inventory_size = 0;

// Add a product to the inventory
void add_product(Product product) {
    inventory[inventory_size] = product;
    inventory_size++;
}

// Remove a product from the inventory
void remove_product(int id) {
    for (int i = 0; i < inventory_size; i++) {
        if (inventory[i].id == id) {
            for (int j = i; j < inventory_size - 1; j++) {
                inventory[j] = inventory[j + 1];
            }
            inventory_size--;
            break;
        }
    }
}

// Find a product by its ID
Product *find_product(int id) {
    for (int i = 0; i < inventory_size; i++) {
        if (inventory[i].id == id) {
            return &inventory[i];
        }
    }
    return NULL;
}

// Print the inventory
void print_inventory() {
    for (int i = 0; i < inventory_size; i++) {
        printf("Product %d: %s (%d units, $%.2f)\n", inventory[i].id, inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

// Main function
int main() {
    // Add some products to the inventory
    Product product1 = {1, "Apple", 10, 1.00};
    Product product2 = {2, "Orange", 5, 1.50};
    Product product3 = {3, "Banana", 15, 2.00};
    add_product(product1);
    add_product(product2);
    add_product(product3);

    // Print the inventory
    print_inventory();

    // Remove a product from the inventory
    remove_product(2);

    // Print the inventory again
    print_inventory();

    // Find a product by its ID
    Product *product4 = find_product(3);
    if (product4 != NULL) {
        printf("Product %d: %s (%d units, $%.2f)\n", product4->id, product4->name, product4->quantity, product4->price);
    } else {
        printf("Product not found.\n");
    }

    return 0;
}