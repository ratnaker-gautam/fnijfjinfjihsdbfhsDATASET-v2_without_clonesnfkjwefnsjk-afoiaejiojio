//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: decentralized
// Decentralized product inventory system in C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct for storing product information
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

// Function to add a product to the inventory
void addProduct(Product* inventory, char* name, int quantity, float price) {
    // Find the next available slot in the inventory
    int i;
    for (i = 0; i < 10; i++) {
        if (inventory[i].quantity == 0) {
            break;
        }
    }

    // Add the product to the inventory
    inventory[i].quantity = quantity;
    inventory[i].price = price;
    strcpy(inventory[i].name, name);
}

// Function to update the quantity of a product in the inventory
void updateQuantity(Product* inventory, char* name, int quantity) {
    // Find the product in the inventory
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }

    // Update the quantity of the product
    inventory[i].quantity = quantity;
}

// Function to print the inventory
void printInventory(Product* inventory) {
    // Print the header
    printf("Name\tQuantity\tPrice\n");

    // Print each product in the inventory
    for (int i = 0; i < 10; i++) {
        if (inventory[i].quantity > 0) {
            printf("%s\t%d\t%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
        }
    }
}

int main() {
    // Create an inventory of 10 products
    Product inventory[10];

    // Add some products to the inventory
    addProduct(inventory, "Apple", 10, 0.50);
    addProduct(inventory, "Banana", 5, 0.25);
    addProduct(inventory, "Orange", 15, 0.30);

    // Update the quantity of one product
    updateQuantity(inventory, "Apple", 5);

    // Print the inventory
    printInventory(inventory);

    return 0;
}