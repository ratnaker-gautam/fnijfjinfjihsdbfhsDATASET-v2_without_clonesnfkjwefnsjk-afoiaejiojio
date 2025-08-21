//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: multivariable
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LENGTH 100

struct Product {
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
};

void addProduct(struct Product* products, int numProducts, char* name, int quantity, float price) {
    if (numProducts >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    strcpy(products[numProducts].name, name);
    products[numProducts].quantity = quantity;
    products[numProducts].price = price;

    numProducts++;
}

void displayProducts(struct Product* products, int numProducts) {
    printf("Product Name\tQuantity\tPrice\n");
    for (int i = 0; i < numProducts; i++) {
        printf("%s\t%d\t%.2f\n", products[i].name, products[i].quantity, products[i].price);
    }
}

void updateProductQuantity(struct Product* products, int numProducts, char* name, int quantity) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity += quantity;
            printf("Quantity of %s updated.\n", name);
            return;
        }
    }

    printf("Product not found.\n");
}

void main() {
    struct Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Apple", 50, 1.50);
    addProduct(products, numProducts, "Banana", 100, 2.00);
    addProduct(products, numProducts, "Orange", 25, 0.75);

    displayProducts(products, numProducts);

    updateProductQuantity(products, numProducts, "Apple", 20);
    displayProducts(products, numProducts);

    updateProductQuantity(products, numProducts, "Pear", 10);
    displayProducts(products, numProducts);
}