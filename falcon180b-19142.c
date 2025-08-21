//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
} product;

void addProduct(product *products, int numProducts, char *name, int quantity, float price) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity += quantity;
            return;
        }
    }
    products[numProducts].name[0] = '\0';
    strcpy(products[numProducts].name, name);
    products[numProducts].quantity = quantity;
    products[numProducts].price = price;
    numProducts++;
}

void removeProduct(product *products, int numProducts, char *name) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = 0;
            products[i].price = 0;
            return;
        }
    }
}

void printProducts(product *products, int numProducts) {
    for (int i = 0; i < numProducts; i++) {
        if (products[i].quantity > 0) {
            printf("%s - %d in stock - $%.2f\n", products[i].name, products[i].quantity, products[i].price);
        }
    }
}

void main() {
    product store[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(store, numProducts, "Aspirin", 100, 10.99);
    addProduct(store, numProducts, "Tylenol", 50, 8.49);
    addProduct(store, numProducts, "Advil", 75, 9.99);

    printProducts(store, numProducts);

    removeProduct(store, numProducts, "Aspirin");

    printProducts(store, numProducts);
}