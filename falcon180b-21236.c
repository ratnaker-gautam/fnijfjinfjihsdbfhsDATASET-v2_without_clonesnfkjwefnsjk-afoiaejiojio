//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
} Product;

void addProduct(Product* products, int count, char* name, int quantity) {
    if (count >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    strncpy(products[count].name, name, MAX_NAME_LEN);
    products[count].quantity = quantity;
    printf("Product added: %s (%d)\n", name, quantity);
}

void updateProductQuantity(Product* products, int count, int quantity) {
    if (count >= MAX_PRODUCTS) {
        printf("Error: Product not found.\n");
        return;
    }

    products[count].quantity = quantity;
    printf("Product updated: %s (%d)\n", products[count].name, quantity);
}

void removeProduct(Product* products, int count) {
    if (count >= MAX_PRODUCTS) {
        printf("Error: Product not found.\n");
        return;
    }

    printf("Product removed: %s\n", products[count].name);
}

void displayProducts(Product* products, int count) {
    printf("Product inventory:\n");
    for (int i = 0; i < count; i++) {
        printf("%s (%d)\n", products[i].name, products[i].quantity);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int count = 0;

    addProduct(products, count, "Apples", 100);
    addProduct(products, count, "Oranges", 200);
    addProduct(products, count, "Bananas", 50);

    displayProducts(products, count);

    updateProductQuantity(products, 0, 75);

    displayProducts(products, count);

    removeProduct(products, 2);

    displayProducts(products, count);

    return 0;
}