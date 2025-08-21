//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50

struct product {
    char name[MAX_NAME_LENGTH];
    int quantity;
};

void addProduct(struct product* products, int numProducts, char* name, int quantity) {
    if (numProducts >= MAX_PRODUCTS) {
        printf("Error: Too many products.\n");
        return;
    }

    strcpy(products[numProducts].name, name);
    products[numProducts].quantity = quantity;
    numProducts++;
}

void removeProduct(struct product* products, int* numProducts, char* name) {
    int i;

    for (i = 0; i < *numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            *numProducts = i;
            break;
        }
    }
}

void printProducts(struct product* products, int numProducts) {
    int i;

    for (i = 0; i < numProducts; i++) {
        printf("%s (%d)\n", products[i].name, products[i].quantity);
    }
}

int main() {
    struct product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Apples", 10);
    addProduct(products, numProducts, "Bananas", 5);
    addProduct(products, numProducts, "Oranges", 15);

    printProducts(products, numProducts);

    removeProduct(products, &numProducts, "Bananas");

    printProducts(products, numProducts);

    return 0;
}