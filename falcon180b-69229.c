//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 10000

typedef struct Product {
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
    count++;
}

void updateProductQuantity(Product* products, int count, int index, int quantity) {
    if (index < 0 || index >= count) {
        printf("Error: Invalid product index.\n");
        return;
    }

    products[index].quantity = quantity;
}

void displayProducts(Product* products, int count) {
    printf("Product Inventory:\n");
    printf("--------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%d. %s: %d\n", i + 1, products[i].name, products[i].quantity);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int count = 0;

    addProduct(products, count, "Apple", 100);
    addProduct(products, count, "Banana", 200);
    addProduct(products, count, "Orange", 300);

    displayProducts(products, count);

    updateProductQuantity(products, count, 0, 150);
    updateProductQuantity(products, count, 2, 250);

    displayProducts(products, count);

    return 0;
}