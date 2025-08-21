//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products
#define MAX_PRODUCTS 100

// Define the product structure
typedef struct Product {
    int id;
    char name[50];
    int quantity;
    float price;
} Product;

// Define the inventory array
Product inventory[MAX_PRODUCTS];

// Initialize the inventory
void initInventory() {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        inventory[i].id = 0;
        strcpy(inventory[i].name, "");
        inventory[i].quantity = 0;
        inventory[i].price = 0.0f;
    }
}

// Add a product to the inventory
void addProduct(Product product) {
    // Find an empty slot in the inventory
    int index = -1;
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].id == 0) {
            index = i;
            break;
        }
    }

    // If there is no empty slot, return an error
    if (index == -1) {
        printf("Error: Inventory is full.\n");
        return;
    }

    // Add the product to the inventory
    inventory[index] = product;
}

// Remove a product from the inventory
void removeProduct(int id) {
    // Find the product in the inventory
    int index = -1;
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].id == id) {
            index = i;
            break;
        }
    }

    // If the product is not found, return an error
    if (index == -1) {
        printf("Error: Product not found.\n");
        return;
    }

    // Remove the product from the inventory
    inventory[index].id = 0;
    strcpy(inventory[index].name, "");
    inventory[index].quantity = 0;
    inventory[index].price = 0.0f;
}

// Update a product in the inventory
void updateProduct(Product product) {
    // Find the product in the inventory
    int index = -1;
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].id == product.id) {
            index = i;
            break;
        }
    }

    // If the product is not found, return an error
    if (index == -1) {
        printf("Error: Product not found.\n");
        return;
    }

    // Update the product in the inventory
    inventory[index] = product;
}

// Get a product from the inventory
Product getProduct(int id) {
    // Find the product in the inventory
    int index = -1;
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].id == id) {
            index = i;
            break;
        }
    }

    // If the product is not found, return an empty product
    if (index == -1) {
        Product emptyProduct;
        emptyProduct.id = 0;
        strcpy(emptyProduct.name, "");
        emptyProduct.quantity = 0;
        emptyProduct.price = 0.0f;
        return emptyProduct;
    }

    // Return the product
    return inventory[index];
}

// Print the inventory
void printInventory() {
    printf("Inventory:\n");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].id != 0) {
            printf("ID: %d, Name: %s, Quantity: %d, Price: %.2f\n", inventory[i].id, inventory[i].name, inventory[i].quantity, inventory[i].price);
        }
    }
}

// Main function
int main() {
    // Initialize the inventory
    initInventory();

    // Add some products to the inventory
    Product product1 = {1, "Apple", 10, 1.0f};
    addProduct(product1);
    Product product2 = {2, "Orange", 5, 0.5f};
    addProduct(product2);
    Product product3 = {3, "Banana", 15, 0.75f};
    addProduct(product3);

    // Print the inventory
    printInventory();

    // Remove a product from the inventory
    removeProduct(2);

    // Update a product in the inventory
    Product product4 = {3, "Banana", 20, 0.85f};
    updateProduct(product4);

    // Get a product from the inventory
    Product product5 = getProduct(3);

    // Print the product
    printf("Product 3: ID: %d, Name: %s, Quantity: %d, Price: %.2f\n", product5.id, product5.name, product5.quantity, product5.price);

    return 0;
}