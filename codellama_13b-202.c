//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: funny
// Product Inventory System
// In this program, we will simulate a funny product inventory system.
// We will have a list of products with their prices, and we will be able to add, remove and update products.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 20

// Product structure
typedef struct {
    char name[MAX_NAME_LENGTH];
    int price;
} Product;

// Product inventory structure
typedef struct {
    Product products[MAX_PRODUCTS];
    int num_products;
} Inventory;

// Add a product to the inventory
void add_product(Inventory* inventory, char* name, int price) {
    if (inventory->num_products == MAX_PRODUCTS) {
        printf("Inventory is full!\n");
        return;
    }

    // Add the product to the inventory
    Product* new_product = &inventory->products[inventory->num_products];
    strcpy(new_product->name, name);
    new_product->price = price;
    inventory->num_products++;
}

// Remove a product from the inventory
void remove_product(Inventory* inventory, char* name) {
    // Find the product in the inventory
    int product_index = -1;
    for (int i = 0; i < inventory->num_products; i++) {
        if (strcmp(inventory->products[i].name, name) == 0) {
            product_index = i;
            break;
        }
    }

    // If the product is not found, print an error message and return
    if (product_index == -1) {
        printf("Product not found!\n");
        return;
    }

    // Remove the product from the inventory
    for (int i = product_index; i < inventory->num_products - 1; i++) {
        inventory->products[i] = inventory->products[i + 1];
    }
    inventory->num_products--;
}

// Update the price of a product
void update_price(Inventory* inventory, char* name, int price) {
    // Find the product in the inventory
    int product_index = -1;
    for (int i = 0; i < inventory->num_products; i++) {
        if (strcmp(inventory->products[i].name, name) == 0) {
            product_index = i;
            break;
        }
    }

    // If the product is not found, print an error message and return
    if (product_index == -1) {
        printf("Product not found!\n");
        return;
    }

    // Update the price of the product
    inventory->products[product_index].price = price;
}

// Print the inventory
void print_inventory(Inventory* inventory) {
    printf("Inventory:\n");
    for (int i = 0; i < inventory->num_products; i++) {
        printf("%s: %d\n", inventory->products[i].name, inventory->products[i].price);
    }
}

int main() {
    // Initialize the inventory
    Inventory inventory;
    inventory.num_products = 0;

    // Add some products to the inventory
    add_product(&inventory, "Apple", 5);
    add_product(&inventory, "Banana", 10);
    add_product(&inventory, "Orange", 15);

    // Remove a product from the inventory
    remove_product(&inventory, "Orange");

    // Update the price of a product
    update_price(&inventory, "Banana", 20);

    // Print the inventory
    print_inventory(&inventory);

    return 0;
}