//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
} Product;

void addProduct(Product* products, int numProducts, char* name, int quantity) {
    if (numProducts >= MAX_PRODUCTS) {
        printf("Error: Too many products!\n");
        return;
    }

    strcpy(products[numProducts].name, name);
    products[numProducts].quantity = quantity;
    numProducts++;
}

void removeProduct(Product* products, int numProducts, int index) {
    if (index < 0 || index >= numProducts) {
        printf("Error: Invalid product index!\n");
        return;
    }

    for (int i = index; i < numProducts - 1; i++) {
        strcpy(products[i].name, products[i+1].name);
        products[i].quantity = products[i+1].quantity;
    }

    numProducts--;
}

void displayProducts(Product* products, int numProducts) {
    printf("Product Inventory:\n");
    printf("-----------------\n");

    for (int i = 0; i < numProducts; i++) {
        printf("%s - %d units\n", products[i].name, products[i].quantity);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Widget A", 100);
    addProduct(products, numProducts, "Widget B", 200);
    addProduct(products, numProducts, "Widget C", 300);

    displayProducts(products, numProducts);

    removeProduct(products, numProducts, 1);

    displayProducts(products, numProducts);

    return 0;
}