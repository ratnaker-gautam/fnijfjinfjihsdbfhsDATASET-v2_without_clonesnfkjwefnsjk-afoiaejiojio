//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_CATEGORY_NAME_LENGTH 50

struct product {
    char name[MAX_PRODUCT_NAME_LENGTH];
    char category[MAX_CATEGORY_NAME_LENGTH];
    int quantity;
    float price;
};

void addProduct(struct product* products, int numProducts, char* name, char* category, int quantity, float price) {
    if (numProducts >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products (%d) reached.\n", MAX_PRODUCTS);
        return;
    }

    strcpy(products[numProducts].name, name);
    strcpy(products[numProducts].category, category);
    products[numProducts].quantity = quantity;
    products[numProducts].price = price;

    numProducts++;
}

void printProduct(struct product p) {
    printf("Product Name: %s\n", p.name);
    printf("Category: %s\n", p.category);
    printf("Quantity: %d\n", p.quantity);
    printf("Price: $%.2f\n\n", p.price);
}

void printAllProducts(struct product* products, int numProducts) {
    printf("Product Inventory:\n");

    for (int i = 0; i < numProducts; i++) {
        printProduct(products[i]);
    }
}

int main() {
    struct product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Apple iPhone X", "Electronics", 50, 999.99);
    addProduct(products, numProducts, "Samsung Galaxy S9", "Electronics", 25, 799.99);
    addProduct(products, numProducts, "Nintendo Switch", "Gaming", 10, 299.99);

    printAllProducts(products, numProducts);

    return 0;
}