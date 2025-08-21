//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100
#define MAX_QUANTITY 1000
#define MAX_PRICE 1000.00

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int quantity;
    double price;
} Product;

void addProduct(Product* products, int numProducts, char* name, char* description, int quantity, double price) {
    if (numProducts >= MAX_PRODUCTS) {
        printf("Error: Cannot add more products. Max limit reached.\n");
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
            memmove(&products[i], &products[i+1], (numProducts - i - 1) * sizeof(Product));
            numProducts--;
            break;
        }
    }
}

void updateProductQuantity(Product* products, int numProducts, char* name, int quantity) {
    int i;

    for (i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            break;
        }
    }
}

void updateProductPrice(Product* products, int numProducts, char* name, double price) {
    int i;

    for (i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].price = price;
            break;
        }
    }
}

void displayProducts(Product* products, int numProducts) {
    int i;

    for (i = 0; i < numProducts; i++) {
        printf("%s\t%s\t%d\t$%.2f\n", products[i].name, products[i].description, products[i].quantity, products[i].price);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Apple", "Red and juicy", 100, 0.50);
    addProduct(products, numProducts, "Banana", "Yellow and sweet", 50, 0.25);
    addProduct(products, numProducts, "Orange", "Orange and tangy", 25, 0.75);
    addProduct(products, numProducts, "Grape", "Green and sour", 75, 0.40);

    displayProducts(products, numProducts);

    removeProduct(products, numProducts, "Banana");

    displayProducts(products, numProducts);

    updateProductQuantity(products, numProducts, "Apple", 200);
    updateProductPrice(products, numProducts, "Orange", 1.00);

    displayProducts(products, numProducts);

    return 0;
}