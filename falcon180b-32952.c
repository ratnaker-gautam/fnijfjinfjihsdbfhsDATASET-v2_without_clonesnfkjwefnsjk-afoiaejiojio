//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_DESCRIPTION_LEN 100
#define MAX_PRICE_LEN 10
#define MAX_QUANTITY_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    char price[MAX_PRICE_LEN];
    int quantity;
} Product;

void addProduct(Product* products, int numProducts, char* name, char* description, char* price, int quantity) {
    if (numProducts >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }
    strcpy(products[numProducts].name, name);
    strcpy(products[numProducts].description, description);
    strcpy(products[numProducts].price, price);
    products[numProducts].quantity = quantity;
    numProducts++;
}

void displayProduct(Product product) {
    printf("Name: %s\n", product.name);
    printf("Description: %s\n", product.description);
    printf("Price: %s\n", product.price);
    printf("Quantity: %d\n\n", product.quantity);
}

void displayProducts(Product* products, int numProducts) {
    printf("Product Inventory:\n");
    for (int i = 0; i < numProducts; i++) {
        displayProduct(products[i]);
    }
}

void updateProductQuantity(Product* products, int numProducts, char* name, int quantity) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            printf("Quantity updated for %s.\n", name);
            return;
        }
    }
    printf("Product not found.\n");
}

int main() {
    Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Apple", "Fresh and juicy", "0.50", 100);
    addProduct(products, numProducts, "Banana", "Ripe and sweet", "0.25", 50);
    addProduct(products, numProducts, "Orange", "Citrusy and tangy", "0.75", 75);

    displayProducts(products, numProducts);

    updateProductQuantity(products, numProducts, "Apple", 150);
    displayProducts(products, numProducts);

    return 0;
}