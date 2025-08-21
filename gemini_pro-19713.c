//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the product structure
typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} Product;

// Define the inventory structure
typedef struct {
    int numProducts;
    Product products[100];
} Inventory;

// Function to create a new product
Product createProduct(int id, char *name, int quantity, float price) {
    Product product;
    product.id = id;
    strcpy(product.name, name);
    product.quantity = quantity;
    product.price = price;
    return product;
}

// Function to add a product to the inventory
void addProduct(Inventory *inventory, Product product) {
    inventory->products[inventory->numProducts] = product;
    inventory->numProducts++;
}

// Function to remove a product from the inventory
void removeProduct(Inventory *inventory, int id) {
    int i;
    for (i = 0; i < inventory->numProducts; i++) {
        if (inventory->products[i].id == id) {
            // Shift the products after the removed product to the left
            for (int j = i; j < inventory->numProducts - 1; j++) {
                inventory->products[j] = inventory->products[j + 1];
            }
            inventory->numProducts--;
            break;
        }
    }
}

// Function to update the quantity of a product in the inventory
void updateQuantity(Inventory *inventory, int id, int newQuantity) {
    int i;
    for (i = 0; i < inventory->numProducts; i++) {
        if (inventory->products[i].id == id) {
            inventory->products[i].quantity = newQuantity;
            break;
        }
    }
}

// Function to print the inventory
void printInventory(Inventory inventory) {
    printf("Inventory:\n");
    for (int i = 0; i < inventory.numProducts; i++) {
        printf("%d %s %d %.2f\n", inventory.products[i].id, inventory.products[i].name, inventory.products[i].quantity, inventory.products[i].price);
    }
}

// Main function
int main() {
    // Create a new inventory
    Inventory inventory;
    inventory.numProducts = 0;

    // Add some products to the inventory
    addProduct(&inventory, createProduct(1, "Apple", 10, 1.0));
    addProduct(&inventory, createProduct(2, "Orange", 5, 1.5));
    addProduct(&inventory, createProduct(3, "Banana", 15, 2.0));

    // Print the inventory
    printInventory(inventory);

    // Remove a product from the inventory
    removeProduct(&inventory, 2);

    // Update the quantity of a product in the inventory
    updateQuantity(&inventory, 1, 20);

    // Print the inventory again
    printInventory(inventory);

    return 0;
}