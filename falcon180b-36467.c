//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

// Structure for each product in inventory
typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} Product;

// Function to add a product to inventory
void addProduct(Product* inventory, int numProducts, char* name, int quantity) {
    if (numProducts >= MAX_PRODUCTS) {
        printf("ERROR: Inventory is full.\n");
        return;
    }

    strcpy(inventory[numProducts].name, name);
    inventory[numProducts].quantity = quantity;
    numProducts++;
}

// Function to remove a product from inventory
void removeProduct(Product* inventory, int numProducts, char* name) {
    int i;

    for (i = 0; i < numProducts; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = 0;
            break;
        }
    }
}

// Function to update the quantity of a product in inventory
void updateProductQuantity(Product* inventory, int numProducts, char* name, int quantity) {
    int i;

    for (i = 0; i < numProducts; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity += quantity;
            break;
        }
    }
}

// Function to display the current inventory
void displayInventory(Product* inventory, int numProducts) {
    int i;

    printf("Current Inventory:\n");
    for (i = 0; i < numProducts; i++) {
        if (inventory[i].quantity > 0) {
            printf("%s: %d\n", inventory[i].name, inventory[i].quantity);
        }
    }
}

// Main function
int main() {
    Product inventory[MAX_PRODUCTS];
    int numProducts = 0;

    // Initialize inventory with some products
    addProduct(inventory, numProducts, "Apples", 50);
    addProduct(inventory, numProducts, "Oranges", 25);
    addProduct(inventory, numProducts, "Bananas", 75);

    // Display initial inventory
    displayInventory(inventory, numProducts);

    // Remove some products from inventory
    removeProduct(inventory, numProducts, "Apples");
    removeProduct(inventory, numProducts, "Bananas");

    // Display updated inventory
    displayInventory(inventory, numProducts);

    // Update the quantity of a product in inventory
    updateProductQuantity(inventory, numProducts, "Oranges", 10);

    // Display final inventory
    displayInventory(inventory, numProducts);

    return 0;
}