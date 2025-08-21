//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a product
typedef struct Product {
    int id;
    char name[50];
    int quantity;
    float price;
} Product;

// Function to add a product to the inventory
void addProduct(Product *inventory, int size, Product product) {
    inventory[size] = product;
}

// Function to search for a product by name
int searchProduct(Product *inventory, int size, char *name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to update the quantity of a product
void updateQuantity(Product *inventory, int size, char *name, int quantity) {
    int index = searchProduct(inventory, size, name);
    if (index != -1) {
        inventory[index].quantity += quantity;
    }
}

// Function to print the inventory
void printInventory(Product *inventory, int size) {
    printf("Product Inventory:\n");
    for (int i = 0; i < size; i++) {
        printf("%d %s %d %.2f\n", inventory[i].id, inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

// Main function
int main() {
    // Create an inventory of 10 products
    Product inventory[10];

    // Add 5 products to the inventory
    addProduct(inventory, 0, (Product) {1, "Apple", 10, 1.0});
    addProduct(inventory, 1, (Product) {2, "Orange", 5, 1.5});
    addProduct(inventory, 2, (Product) {3, "Banana", 15, 0.5});
    addProduct(inventory, 3, (Product) {4, "Grape", 8, 2.0});
    addProduct(inventory, 4, (Product) {5, "Strawberry", 12, 1.2});

    // Search for a product by name
    int index = searchProduct(inventory, 5, "Apple");
    if (index != -1) {
        printf("Product found: %s (%d)\n", inventory[index].name, inventory[index].id);
    } else {
        printf("Product not found.\n");
    }

    // Update the quantity of a product
    updateQuantity(inventory, 5, "Banana", 5);

    // Print the inventory
    printInventory(inventory, 5);

    return 0;
}