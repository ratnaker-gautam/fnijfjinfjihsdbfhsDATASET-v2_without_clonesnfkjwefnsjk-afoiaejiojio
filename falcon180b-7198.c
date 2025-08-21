//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

struct Product {
    char name[MAX_NAME_LENGTH];
    int quantity;
};

void addProduct(struct Product* products, int numProducts, char* name, int quantity) {
    int i;
    for (i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity += quantity;
            return;
        }
    }
    strcpy(products[numProducts].name, name);
    products[numProducts].quantity = quantity;
    numProducts++;
}

void removeProduct(struct Product* products, int numProducts, char* name) {
    int i;
    for (i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = 0;
            return;
        }
    }
}

void printProducts(struct Product* products, int numProducts) {
    int i;
    for (i = 0; i < numProducts; i++) {
        if (products[i].quantity > 0) {
            printf("%s: %d\n", products[i].name, products[i].quantity);
        }
    }
}

int main() {
    struct Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Fusion Cells", 50);
    addProduct(products, numProducts, "Microfusion Cells", 25);
    addProduct(products, numProducts, "Plasma Cartridges", 75);
    addProduct(products, numProducts, "Laser Rifles", 10);
    addProduct(products, numProducts, "Plasma Rifles", 5);

    printProducts(products, numProducts);

    removeProduct(products, numProducts, "Fusion Cells");

    printProducts(products, numProducts);

    return 0;
}