//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: inquisitive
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

void addProduct(Product products[], int count, char name[], int quantity) {
    if (count >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    strncpy(products[count].name, name, MAX_NAME_LEN);
    products[count].quantity = quantity;
    count++;
}

void removeProduct(Product products[], int count, char name[]) {
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = 0;
            break;
        }
    }
}

void updateProductQuantity(Product products[], int count, char name[], int quantity) {
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity += quantity;
            break;
        }
    }
}

void displayProducts(Product products[], int count) {
    int i;

    for (i = 0; i < count; i++) {
        if (products[i].quantity > 0) {
            printf("%s: %d\n", products[i].name, products[i].quantity);
        }
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int count = 0;

    addProduct(products, count, "Apple", 10);
    addProduct(products, count, "Banana", 5);
    addProduct(products, count, "Cherry", 20);

    displayProducts(products, count);

    removeProduct(products, count, "Banana");

    displayProducts(products, count);

    updateProductQuantity(products, count, "Apple", -5);

    displayProducts(products, count);

    return 0;
}