//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50

struct product {
    char name[MAX_NAME_LENGTH];
    int quantity;
};

void addProduct(struct product *products, int numProducts, char *name, int quantity) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity += quantity;
            return;
        }
    }

    strcpy(products[numProducts].name, name);
    products[numProducts].quantity = quantity;
    numProducts++;
}

void removeProduct(struct product *products, int numProducts, char *name) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            for (int j = i; j < numProducts - 1; j++) {
                strcpy(products[j].name, products[j + 1].name);
                products[j].quantity = products[j + 1].quantity;
            }
            numProducts--;
            return;
        }
    }
}

void printProducts(struct product *products, int numProducts) {
    for (int i = 0; i < numProducts; i++) {
        printf("%s: %d\n", products[i].name, products[i].quantity);
    }
}

int main() {
    struct product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Apples", 50);
    addProduct(products, numProducts, "Bananas", 25);
    addProduct(products, numProducts, "Oranges", 75);

    printProducts(products, numProducts);

    removeProduct(products, numProducts, "Bananas");

    printProducts(products, numProducts);

    return 0;
}