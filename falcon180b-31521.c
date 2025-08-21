//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 100

struct Product {
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
};

void addProduct(struct Product *products, int numProducts, char *name, int quantity, float price) {
    if (numProducts < MAX_PRODUCTS) {
        strcpy(products[numProducts].name, name);
        products[numProducts].quantity = quantity;
        products[numProducts].price = price;
        numProducts++;
    } else {
        printf("Error: Maximum number of products reached.\n");
    }
}

void removeProduct(struct Product *products, int numProducts, char *name) {
    int i;
    for (i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            numProducts--;
            break;
        }
    }
}

void updateProductQuantity(struct Product *products, int numProducts, char *name, int quantity) {
    int i;
    for (i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            break;
        }
    }
}

void displayProducts(struct Product *products, int numProducts) {
    printf("Product Inventory:\n");
    printf("--------------------\n");
    printf("Name\t\tQuantity\tPrice\n");
    printf("--------------------\n");
    for (int i = 0; i < numProducts; i++) {
        printf("%s\t\t%d\t\t$%.2f\n", products[i].name, products[i].quantity, products[i].price);
    }
}

int main() {
    struct Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Apple", 50, 0.99);
    addProduct(products, numProducts, "Banana", 30, 0.75);
    displayProducts(products, numProducts);

    removeProduct(products, numProducts, "Apple");
    displayProducts(products, numProducts);

    updateProductQuantity(products, numProducts, "Banana", 20);
    displayProducts(products, numProducts);

    return 0;
}