//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Define the product structure
struct product {
    int id;
    char name[50];
    int quantity;
    float price;
};

// Define the product inventory system
struct inventory {
    struct product products[100];
    int count;
};

// Create a new product
struct product create_product(int id, char* name, int quantity, float price) {
    struct product product;
    product.id = id;
    strcpy(product.name, name);
    product.quantity = quantity;
    product.price = price;
    return product;
}

// Add a product to the inventory
void add_product(struct inventory* inventory, struct product product) {
    inventory->products[inventory->count] = product;
    inventory->count++;
}

// Print the inventory
void print_inventory(struct inventory* inventory) {
    for (int i = 0; i < inventory->count; i++) {
        printf("Product ID: %d\n", inventory->products[i].id);
        printf("Product Name: %s\n", inventory->products[i].name);
        printf("Product Quantity: %d\n", inventory->products[i].quantity);
        printf("Product Price: %.2f\n\n", inventory->products[i].price);
    }
}

// Search for a product by ID
struct product* search_product_by_id(struct inventory* inventory, int id) {
    for (int i = 0; i < inventory->count; i++) {
        if (inventory->products[i].id == id) {
            return &inventory->products[i];
        }
    }
    return NULL;
}

// Search for a product by name
struct product* search_product_by_name(struct inventory* inventory, char* name) {
    for (int i = 0; i < inventory->count; i++) {
        if (strcmp(inventory->products[i].name, name) == 0) {
            return &inventory->products[i];
        }
    }
    return NULL;
}

// Update a product
void update_product(struct inventory* inventory, struct product product) {
    for (int i = 0; i < inventory->count; i++) {
        if (inventory->products[i].id == product.id) {
            inventory->products[i] = product;
            return;
        }
    }
}

// Remove a product from the inventory
void remove_product(struct inventory* inventory, int id) {
    for (int i = 0; i < inventory->count; i++) {
        if (inventory->products[i].id == id) {
            for (int j = i; j < inventory->count - 1; j++) {
                inventory->products[j] = inventory->products[j + 1];
            }
            inventory->count--;
            return;
        }
    }
}

// Main function
int main() {
    // Create an inventory
    struct inventory inventory;
    inventory.count = 0;

    // Add some products to the inventory
    struct product product1 = create_product(1, "Apple", 10, 1.00);
    add_product(&inventory, product1);

    struct product product2 = create_product(2, "Orange", 5, 1.50);
    add_product(&inventory, product2);

    struct product product3 = create_product(3, "Banana", 15, 2.00);
    add_product(&inventory, product3);

    // Print the inventory
    printf("Inventory:\n");
    print_inventory(&inventory);

    // Search for a product by ID
    struct product* product = search_product_by_id(&inventory, 2);
    if (product != NULL) {
        printf("Product found:\n");
        printf("Product ID: %d\n", product->id);
        printf("Product Name: %s\n", product->name);
        printf("Product Quantity: %d\n", product->quantity);
        printf("Product Price: %.2f\n", product->price);
    } else {
        printf("Product not found.\n");
    }

    // Update a product
    product->quantity = 10;
    update_product(&inventory, *product);

    // Print the inventory
    printf("Updated inventory:\n");
    print_inventory(&inventory);

    // Remove a product from the inventory
    remove_product(&inventory, 3);

    // Print the inventory
    printf("Inventory after removing a product:\n");
    print_inventory(&inventory);

    return 0;
}