//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: retro
#include <stdio.h>
#include <string.h>

#define WAREHOUSE_SIZE 100
#define PRODUCT_NAME_SIZE 30
#define PRODUCT_DESC_SIZE 100

typedef struct {
    char name[PRODUCT_NAME_SIZE];
    char description[PRODUCT_DESC_SIZE];
    int quantity;
} Product;

Product warehouse[WAREHOUSE_SIZE];
int numProducts = 0;

void addProduct(Product product) {
    if (numProducts < WAREHOUSE_SIZE) {
        warehouse[numProducts++] = product;
    } else {
        printf("Warehouse is full!\n");
    }
}

void removeProduct(char *name) {
    int i;
    for (i = 0; i < numProducts; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            warehouse[i] = warehouse[--numProducts];
            break;
        }
    }
    if (i == numProducts) {
        printf("Product not found!\n");
    }
}

void listProducts() {
    int i;
    for (i = 0; i < numProducts; i++) {
        printf("%s (%d): %s\n", warehouse[i].name, warehouse[i].quantity, warehouse[i].description);
    }
}

int main() {
    Product product1 = {"Computer", "A powerful machine for work and play", 10};
    Product product2 = {"Printer", "A device for printing documents", 5};
    addProduct(product1);
    addProduct(product2);
    listProducts();
    removeProduct("Printer");
    listProducts();
    return 0;
}