//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

// Product structure
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

// Function to create a new product
Product *createProduct(char *name, int quantity, float price) {
    Product *product = malloc(sizeof(Product));
    if (product == NULL) {
        return NULL;
    }
    strcpy(product->name, name);
    product->quantity = quantity;
    product->price = price;
    return product;
}

// Function to add a product to the inventory
void addProduct(Product *products[], int *numProducts, Product *product) {
    if (*numProducts >= MAX_PRODUCTS) {
        printf("Inventory is full\n");
        return;
    }
    products[*numProducts] = product;
    (*numProducts)++;
}

// Function to remove a product from the inventory
void removeProduct(Product *products[], int *numProducts, char *name) {
    int i;
    for (i = 0; i < *numProducts; i++) {
        if (strcmp(products[i]->name, name) == 0) {
            free(products[i]);
            products[i] = products[*numProducts - 1];
            (*numProducts)--;
            return;
        }
    }
    printf("Product not found\n");
}

// Function to update the quantity of a product
void updateQuantity(Product *products[], int *numProducts, char *name, int quantity) {
    int i;
    for (i = 0; i < *numProducts; i++) {
        if (strcmp(products[i]->name, name) == 0) {
            products[i]->quantity = quantity;
            return;
        }
    }
    printf("Product not found\n");
}

// Function to print the inventory
void printInventory(Product *products[], int numProducts) {
    int i;
    for (i = 0; i < numProducts; i++) {
        printf("%s: %d, %.2f\n", products[i]->name, products[i]->quantity, products[i]->price);
    }
}

// Main function
int main() {
    // Create an array of products
    Product *products[MAX_PRODUCTS];
    int numProducts = 0;

    // Add some products to the inventory
    addProduct(products, &numProducts, createProduct("Apple", 10, 1.0));
    addProduct(products, &numProducts, createProduct("Orange", 5, 1.5));
    addProduct(products, &numProducts, createProduct("Banana", 12, 2.0));

    // Print the inventory
    printf("Inventory:\n");
    printInventory(products, numProducts);

    // Remove a product from the inventory
    removeProduct(products, &numProducts, "Banana");

    // Print the inventory
    printf("\nInventory:\n");
    printInventory(products, numProducts);

    // Update the quantity of a product
    updateQuantity(products, &numProducts, "Apple", 20);

    // Print the inventory
    printf("\nInventory:\n");
    printInventory(products, numProducts);

    // Free the memory allocated for the products
    for (int i = 0; i < numProducts; i++) {
        free(products[i]);
    }

    return 0;
}