//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 1000

// Struct to represent a product
typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
} Product;

// Function to add a product to the inventory
void addProduct(Product* inventory, int size, char* name, int quantity) {
    for (int i = 0; i < size; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity += quantity;
            return;
        }
    }

    // If the product doesn't exist, add it to the inventory
    strcpy(inventory[size].name, name);
    inventory[size].quantity = quantity;
    size++;
}

// Function to remove a product from the inventory
void removeProduct(Product* inventory, int size, char* name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = 0;
            return;
        }
    }
}

// Function to update the quantity of a product in the inventory
void updateQuantity(Product* inventory, int size, char* name, int quantity) {
    for (int i = 0; i < size; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = quantity;
            return;
        }
    }
}

// Function to display the inventory
void displayInventory(Product* inventory, int size) {
    printf("Inventory:\n");
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", inventory[i].name, inventory[i].quantity);
    }
}

int main() {
    // Initialize the inventory
    Product inventory[MAX_PRODUCTS];
    int size = 0;

    // Add some products to the inventory
    addProduct(inventory, size, "Apples", 100);
    addProduct(inventory, size, "Oranges", 50);
    addProduct(inventory, size, "Bananas", 25);

    // Display the inventory
    displayInventory(inventory, size);

    // Remove a product from the inventory
    removeProduct(inventory, size, "Oranges");

    // Display the updated inventory
    displayInventory(inventory, size);

    // Update the quantity of a product in the inventory
    updateQuantity(inventory, size, "Apples", 75);

    // Display the updated inventory
    displayInventory(inventory, size);

    return 0;
}