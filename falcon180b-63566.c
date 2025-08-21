//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    float price;
} Product;

void addProduct(Product products[], int numProducts, char* name, int quantity, float price) {
    if (numProducts >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached!\n");
        return;
    }

    strcpy(products[numProducts].name, name);
    products[numProducts].quantity = quantity;
    products[numProducts].price = price;

    numProducts++;
}

void displayProducts(Product products[], int numProducts) {
    printf("Product Name\tQuantity\tPrice\n");

    for (int i = 0; i < numProducts; i++) {
        printf("%s\t\t%d\t\t$%.2f\n", products[i].name, products[i].quantity, products[i].price);
    }
}

void searchProduct(Product products[], int numProducts, char* name) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            printf("Product found!\n");
            printf("Product Name: %s\n", products[i].name);
            printf("Quantity: %d\n", products[i].quantity);
            printf("Price: $%.2f\n", products[i].price);
            return;
        }
    }

    printf("Product not found!\n");
}

void updateProductQuantity(Product products[], int numProducts, char* name, int quantity) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            printf("Product quantity updated successfully!\n");
            return;
        }
    }

    printf("Product not found!\n");
}

void main() {
    Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Apple", 100, 0.50);
    addProduct(products, numProducts, "Orange", 200, 0.75);
    addProduct(products, numProducts, "Banana", 300, 1.00);

    displayProducts(products, numProducts);

    searchProduct(products, numProducts, "Orange");

    updateProductQuantity(products, numProducts, "Apple", 150);

    displayProducts(products, numProducts);
}