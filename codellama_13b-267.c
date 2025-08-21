//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: relaxed
/*
 * C Product Inventory System Example Program
 *
 * This program allows you to manage a product inventory system in a relaxed style.
 * It allows you to add, remove, and update products, as well as view the inventory.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a product
typedef struct {
    char name[50];
    int quantity;
    double price;
} Product;

// Function to add a product to the inventory
void addProduct(Product* inventory, int* inventorySize, char* name, int quantity, double price) {
    // Check if the inventory is full
    if (*inventorySize >= 100) {
        printf("Inventory is full, cannot add more products.\n");
        return;
    }

    // Add the product to the inventory
    strcpy(inventory[*inventorySize].name, name);
    inventory[*inventorySize].quantity = quantity;
    inventory[*inventorySize].price = price;
    (*inventorySize)++;
}

// Function to remove a product from the inventory
void removeProduct(Product* inventory, int* inventorySize, char* name) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < *inventorySize; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // If the product was found, remove it from the inventory
    if (i < *inventorySize) {
        for (int j = i; j < *inventorySize - 1; j++) {
            inventory[j] = inventory[j + 1];
        }
        (*inventorySize)--;
    } else {
        printf("Product not found in inventory.\n");
    }
}

// Function to update a product's quantity in the inventory
void updateProductQuantity(Product* inventory, int* inventorySize, char* name, int quantity) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < *inventorySize; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // If the product was found, update its quantity
    if (i < *inventorySize) {
        inventory[i].quantity = quantity;
    } else {
        printf("Product not found in inventory.\n");
    }
}

// Function to update a product's price in the inventory
void updateProductPrice(Product* inventory, int* inventorySize, char* name, double price) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < *inventorySize; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // If the product was found, update its price
    if (i < *inventorySize) {
        inventory[i].price = price;
    } else {
        printf("Product not found in inventory.\n");
    }
}

// Function to view the inventory
void viewInventory(Product* inventory, int inventorySize) {
    printf("Inventory:\n");
    for (int i = 0; i < inventorySize; i++) {
        printf("%s: %d units @ $%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

int main() {
    // Initialize the inventory
    Product inventory[100];
    int inventorySize = 0;

    // Add some products to the inventory
    addProduct(inventory, &inventorySize, "Apple", 10, 0.5);
    addProduct(inventory, &inventorySize, "Banana", 20, 0.3);
    addProduct(inventory, &inventorySize, "Cherry", 30, 0.7);

    // Update a product's quantity
    updateProductQuantity(inventory, &inventorySize, "Banana", 25);

    // Update a product's price
    updateProductPrice(inventory, &inventorySize, "Apple", 0.6);

    // Remove a product from the inventory
    removeProduct(inventory, &inventorySize, "Cherry");

    // View the inventory
    viewInventory(inventory, inventorySize);

    return 0;
}