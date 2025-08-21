//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Product structure
typedef struct Product {
    char name[50];
    int quantity;
    float price;
} Product;

// Inventory array
Product inventory[100];

// Functions
void addProduct(Product product);
void removeProduct(char *name);
void updateProduct(char *name, int quantity, float price);
void displayInventory();

// Main function
int main() {
    // Add some products to the inventory
    addProduct((Product) {"Apple", 10, 0.50});
    addProduct((Product) {"Orange", 15, 0.75});
    addProduct((Product) {"Banana", 20, 1.00});
    addProduct((Product) {"Grape", 25, 1.25});
    addProduct((Product) {"Strawberry", 30, 1.50});

    // Display the inventory
    displayInventory();

    // Remove a product from the inventory
    removeProduct("Banana");

    // Update a product in the inventory
    updateProduct("Apple", 15, 0.60);

    // Display the updated inventory
    displayInventory();

    return 0;
}

// Functions
void addProduct(Product product) {
    int i;

    // Find an empty slot in the inventory array
    for (i = 0; i < 100; i++) {
        if (strcmp(inventory[i].name, "") == 0) {
            break;
        }
    }

    // If an empty slot was found, add the new product to the inventory
    if (i < 100) {
        strcpy(inventory[i].name, product.name);
        inventory[i].quantity = product.quantity;
        inventory[i].price = product.price;
    }
}

void removeProduct(char *name) {
    int i;

    // Find the product in the inventory array
    for (i = 0; i < 100; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // If the product was found, remove it from the inventory
    if (i < 100) {
        strcpy(inventory[i].name, "");
        inventory[i].quantity = 0;
        inventory[i].price = 0.00;
    }
}

void updateProduct(char *name, int quantity, float price) {
    int i;

    // Find the product in the inventory array
    for (i = 0; i < 100; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // If the product was found, update its quantity and price
    if (i < 100) {
        inventory[i].quantity = quantity;
        inventory[i].price = price;
    }
}

void displayInventory() {
    int i;

    // Display the inventory in a tabular format
    printf("%-20s%-10s%-10s\n", "Product", "Quantity", "Price");
    printf("----------------------------------------\n");
    for (i = 0; i < 100; i++) {
        if (strcmp(inventory[i].name, "") != 0) {
            printf("%-20s%-10d%-10.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
        }
    }
    printf("\n");
}