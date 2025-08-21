//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int quantity;
    double price;
} Product;

void addProduct(Product* products, int numProducts, char* name, char* description, int quantity, double price) {
    if (numProducts >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    strncpy(products[numProducts].name, name, MAX_NAME_LENGTH);
    strncpy(products[numProducts].description, description, MAX_DESCRIPTION_LENGTH);
    products[numProducts].quantity = quantity;
    products[numProducts].price = price;

    numProducts++;
}

void removeProduct(Product* products, int numProducts, char* name) {
    int i;

    for (i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i] = products[numProducts - 1];
            numProducts--;
            break;
        }
    }
}

void printProducts(Product* products, int numProducts) {
    int i;

    for (i = 0; i < numProducts; i++) {
        printf("%s - %s - %d - $%.2f\n", products[i].name, products[i].description, products[i].quantity, products[i].price);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Widget A", "A small widget for doing things", 10, 5.99);
    addProduct(products, numProducts, "Widget B", "A larger widget for doing more things", 5, 9.99);

    printProducts(products, numProducts);

    removeProduct(products, numProducts, "Widget A");

    printProducts(products, numProducts);

    return 0;
}