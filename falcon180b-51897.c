//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} Product;

void addProduct(Product* products, int numProducts, char* name, int quantity) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity += quantity;
            return;
        }
    }
    strncpy(products[numProducts].name, name, MAX_NAME_LENGTH);
    products[numProducts].quantity = quantity;
    numProducts++;
}

void removeProduct(Product* products, int numProducts, char* name) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i] = products[numProducts - 1];
            numProducts--;
            return;
        }
    }
}

void updateProductQuantity(Product* products, int numProducts, char* name, int quantity) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            return;
        }
    }
}

void displayProducts(Product* products, int numProducts) {
    for (int i = 0; i < numProducts; i++) {
        printf("%s: %d\n", products[i].name, products[i].quantity);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Apples", 10);
    addProduct(products, numProducts, "Oranges", 20);
    addProduct(products, numProducts, "Bananas", 30);

    displayProducts(products, numProducts);

    updateProductQuantity(products, numProducts, "Apples", 15);

    displayProducts(products, numProducts);

    removeProduct(products, numProducts, "Oranges");

    displayProducts(products, numProducts);

    return 0;
}