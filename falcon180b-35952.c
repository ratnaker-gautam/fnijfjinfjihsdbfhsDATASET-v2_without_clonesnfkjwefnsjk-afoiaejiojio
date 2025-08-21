//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_SKU_LEN 20
#define MAX_PRICE_LEN 10
#define MAX_QUANTITY_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char sku[MAX_SKU_LEN];
    char price[MAX_PRICE_LEN];
    char quantity[MAX_QUANTITY_LEN];
} Product;

void addProduct(Product *products, int numProducts, char *name, char *sku, char *price, char *quantity) {
    if (numProducts >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    strncpy(products[numProducts].name, name, MAX_NAME_LEN);
    strncpy(products[numProducts].sku, sku, MAX_SKU_LEN);
    strncpy(products[numProducts].price, price, MAX_PRICE_LEN);
    strncpy(products[numProducts].quantity, quantity, MAX_QUANTITY_LEN);

    numProducts++;
}

void displayProducts(Product *products, int numProducts) {
    printf("Product Name\tSKU\tPrice\tQuantity\n");
    for (int i = 0; i < numProducts; i++) {
        printf("%s\t%s\t%s\t%s\n", products[i].name, products[i].sku, products[i].price, products[i].quantity);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Apple", "APL-001", "1.00", "100");
    addProduct(products, numProducts, "Banana", "BAN-001", "0.50", "200");
    addProduct(products, numProducts, "Orange", "ORG-001", "0.75", "150");

    displayProducts(products, numProducts);

    return 0;
}