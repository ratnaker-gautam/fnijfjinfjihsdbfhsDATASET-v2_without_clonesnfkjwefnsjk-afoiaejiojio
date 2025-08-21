//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants
#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_PRICE_LEN 10

// Define data structure for product inventory
typedef struct {
    char name[MAX_NAME_LEN];
    int price;
} Product;

// Function to add a new product to the inventory
void addProduct(Product* inventory, int* numProducts, char* name, int price) {
    // Check if the inventory is full
    if (*numProducts == MAX_PRODUCTS) {
        printf("Inventory is full, cannot add more products.\n");
        return;
    }

    // Add the new product to the inventory
    strcpy(inventory[*numProducts].name, name);
    inventory[*numProducts].price = price;
    (*numProducts)++;
}

// Function to remove a product from the inventory
void removeProduct(Product* inventory, int* numProducts, int index) {
    // Check if the index is valid
    if (index < 0 || index >= *numProducts) {
        printf("Invalid index, cannot remove product.\n");
        return;
    }

    // Remove the product from the inventory
    memmove(&inventory[index], &inventory[index + 1], (*numProducts - index - 1) * sizeof(Product));
    (*numProducts)--;
}

// Function to print the inventory
void printInventory(Product* inventory, int numProducts) {
    // Print the inventory
    for (int i = 0; i < numProducts; i++) {
        printf("%s: %d\n", inventory[i].name, inventory[i].price);
    }
}

int main() {
    // Initialize the inventory
    Product inventory[MAX_PRODUCTS];
    int numProducts = 0;

    // Add some products to the inventory
    addProduct(inventory, &numProducts, "Apple", 5);
    addProduct(inventory, &numProducts, "Banana", 3);
    addProduct(inventory, &numProducts, "Orange", 4);
    addProduct(inventory, &numProducts, "Grape", 6);

    // Remove a product from the inventory
    removeProduct(inventory, &numProducts, 1);

    // Print the inventory
    printInventory(inventory, numProducts);

    return 0;
}