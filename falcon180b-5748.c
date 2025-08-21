//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100 // Maximum number of products in inventory
#define MAX_NAME_LEN 50 // Maximum length of product name
#define MAX_QUANTITY 1000 // Maximum quantity of a product

struct Product {
    char name[MAX_NAME_LEN];
    int quantity;
    float price;
};

void addProduct(struct Product* products, int numProducts, char* name, int quantity, float price) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity += quantity;
            return;
        }
    }
    strncpy(products[numProducts].name, name, MAX_NAME_LEN);
    products[numProducts].quantity = quantity;
    products[numProducts].price = price;
    numProducts++;
}

void removeProduct(struct Product* products, int numProducts, char* name) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = 0;
            return;
        }
    }
}

void displayProducts(struct Product* products, int numProducts) {
    printf("Product Inventory:\n");
    printf("---------------------\n");
    for (int i = 0; i < numProducts; i++) {
        if (products[i].quantity > 0) {
            printf("%-20s %8d $%.2f\n", products[i].name, products[i].quantity, products[i].price);
        }
    }
}

int main() {
    struct Product products[MAX_PRODUCTS];
    int numProducts = 0;

    // Initialize inventory with some products
    addProduct(products, numProducts, "Apples", 50, 0.99);
    addProduct(products, numProducts, "Oranges", 30, 0.89);
    addProduct(products, numProducts, "Bananas", 100, 0.49);

    printf("Initial Inventory:\n");
    displayProducts(products, numProducts);

    removeProduct(products, numProducts, "Apples");

    printf("\nAfter removing Apples:\n");
    displayProducts(products, numProducts);

    addProduct(products, numProducts, "Grapes", 75, 1.29);

    printf("\nAfter adding Grapes:\n");
    displayProducts(products, numProducts);

    return 0;
}