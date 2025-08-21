//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000

typedef struct {
    char name[100];
    int quantity;
    double price;
} Product;

void addProduct(Product* products, int numProducts, char* name, int quantity, double price) {
    if (numProducts >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    strcpy(products[numProducts].name, name);
    products[numProducts].quantity = quantity;
    products[numProducts].price = price;
    numProducts++;
}

void removeProduct(Product* products, int numProducts, char* name) {
    int i;

    for (i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            memmove(&products[i], &products[i+1], (numProducts-i-1)*sizeof(Product));
            numProducts--;
            break;
        }
    }
}

void updateProduct(Product* products, int numProducts, char* name, int quantity, double price) {
    int i;

    for (i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            products[i].price = price;
            break;
        }
    }
}

void displayProducts(Product* products, int numProducts) {
    int i;

    for (i = 0; i < numProducts; i++) {
        printf("%s\t%d\t$%.2f\n", products[i].name, products[i].quantity, products[i].price);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Widget", 100, 10.99);
    addProduct(products, numProducts, "Gadget", 50, 19.99);

    displayProducts(products, numProducts);

    removeProduct(products, numProducts, "Widget");

    displayProducts(products, numProducts);

    updateProduct(products, numProducts, "Gadget", 75, 22.99);

    displayProducts(products, numProducts);

    return 0;
}