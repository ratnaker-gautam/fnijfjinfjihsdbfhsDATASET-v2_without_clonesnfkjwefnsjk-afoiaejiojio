//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a product
struct Product {
    char name[50];
    int quantity;
    float price;
};

// Function to add a product to the inventory
void addProduct(struct Product *product, char *name, int quantity, float price) {
    strcpy(product->name, name);
    product->quantity = quantity;
    product->price = price;
}

// Function to remove a product from the inventory
void removeProduct(struct Product *product) {
    product->quantity--;
}

// Function to update the price of a product
void updatePrice(struct Product *product, float newPrice) {
    product->price = newPrice;
}

// Function to print the inventory
void printInventory(struct Product *products, int numProducts) {
    for (int i = 0; i < numProducts; i++) {
        printf("%s: %d units, $%.2f each\n", products[i].name, products[i].quantity, products[i].price);
    }
}

int main() {
    // Create an array of Product structures
    struct Product products[10];

    // Add some products to the inventory
    addProduct(&products[0], "Apple", 10, 1.50);
    addProduct(&products[1], "Banana", 20, 0.50);
    addProduct(&products[2], "Orange", 30, 2.00);

    // Remove some products from the inventory
    removeProduct(&products[1]);
    removeProduct(&products[2]);

    // Update the price of a product
    updatePrice(&products[0], 2.00);

    // Print the inventory
    printInventory(products, 3);

    return 0;
}