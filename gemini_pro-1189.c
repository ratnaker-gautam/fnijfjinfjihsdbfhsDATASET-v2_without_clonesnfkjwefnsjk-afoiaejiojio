//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Product structure
typedef struct Product {
    int id;
    char name[50];
    int quantity;
    float price;
} Product;

// Array of products
Product products[100];

// Number of products
int numProducts = 0;

// Function to add a product
void addProduct(Product product) {
    products[numProducts] = product;
    numProducts++;
}

// Function to remove a product by index
void removeProduct(int index) {
    for (int i = index; i < numProducts - 1; i++) {
        products[i] = products[i + 1];
    }
    numProducts--;
}

// Function to search for a product by name
Product* findProductByName(char* name) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            return &products[i];
        }
    }
    return NULL;
}

// Function to print the inventory
void printInventory() {
    printf("Inventory:\n");
    for (int i = 0; i < numProducts; i++) {
        printf("%d %s %d %f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
    }
}

// Main function
int main() {
    // Add some products to the inventory
    addProduct((Product) {1, "Apple", 10, 1.0});
    addProduct((Product) {2, "Orange", 5, 1.5});
    addProduct((Product) {3, "Banana", 15, 2.0});

    // Print the inventory
    printInventory();

    // Remove a product by index
    removeProduct(1);

    // Print the inventory again
    printInventory();

    // Search for a product by name
    Product* product = findProductByName("Banana");
    if (product != NULL) {
        printf("Found product: %s\n", product->name);
    } else {
        printf("Product not found.\n");
    }

    return 0;
}