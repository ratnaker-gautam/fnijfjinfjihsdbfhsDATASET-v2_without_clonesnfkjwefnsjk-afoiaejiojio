//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_SIZE 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_SIZE];
    int quantity;
} Product;

void addProduct(Product *products, int numProducts, char *name, int quantity) {
    if (numProducts >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    strcpy(products[numProducts].name, name);
    products[numProducts].quantity = quantity;
    numProducts++;
}

void removeProduct(Product *products, int numProducts, char *name) {
    int i;
    for (i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            memmove(&products[i], &products[i + 1], (numProducts - i - 1) * sizeof(Product));
            numProducts--;
            break;
        }
    }
}

void displayProducts(Product *products, int numProducts) {
    printf("Product Inventory:\n");
    printf("--------------------\n");
    printf("Name\t\tQuantity\n");

    for (int i = 0; i < numProducts; i++) {
        printf("%s\t\t%d\n", products[i].name, products[i].quantity);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Apples", 100);
    addProduct(products, numProducts, "Oranges", 200);
    addProduct(products, numProducts, "Bananas", 50);

    displayProducts(products, numProducts);

    removeProduct(products, numProducts, "Bananas");

    displayProducts(products, numProducts);

    return 0;
}