//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: futuristic
#include <stdio.h>

// Define a struct to represent a product
typedef struct {
    char name[50];
    int quantity;
} Product;

// Define an array to represent the inventory
Product products[5];

// Function to add a product to the inventory
void addProduct(char* name, int quantity) {
    if (quantity > 0) {
        for (int i = 0; i < 5; i++) {
            if (strcmp(products[i].name, name) == 0) {
                products[i].quantity += quantity;
                return;
            }
        }
        printf("Product '%s' already exists in the inventory.\n", name);
    } else {
        printf("Invalid quantity. Quantity must be greater than 0.\n");
    }
}

// Function to remove a product from the inventory
void removeProduct(char* name) {
    for (int i = 0; i < 5; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity -= 1;
            if (products[i].quantity <= 0) {
                printf("Product '%s' has been removed from the inventory.\n", name);
            } else {
                printf("Product '%s' still exists in the inventory.\n", name);
            }
            return;
        }
    }
    printf("Product '%s' does not exist in the inventory.\n", name);
}

// Function to update the quantity of a product in the inventory
void updateQuantity(char* name, int quantity) {
    for (int i = 0; i < 5; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            printf("Quantity of product '%s' has been updated to %d.\n", name, quantity);
            return;
        }
    }
    printf("Product '%s' does not exist in the inventory.\n", name);
}

int main() {
    printf("Welcome to the Galactic Product Inventory System!\n");

    // Add some products to the inventory
    addProduct("Spaceship Fuel", 100);
    addProduct("Energy Bars", 50);
    addProduct("Galactic Credits", 500);

    // Remove a product from the inventory
    removeProduct("Energy Bars");

    // Update the quantity of a product in the inventory
    updateQuantity("Galactic Credits", 300);

    return 0;
}