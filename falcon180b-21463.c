//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: retro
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
    for(int i=0; i<numProducts; i++) {
        if(strcmp(products[i].name, name) == 0) {
            products[i].quantity += quantity;
            return;
        }
    }
    strcpy(products[numProducts].name, name);
    products[numProducts].quantity = quantity;
    numProducts++;
}

void removeProduct(Product* products, int numProducts, char* name) {
    for(int i=0; i<numProducts; i++) {
        if(strcmp(products[i].name, name) == 0) {
            for(int j=i; j<numProducts-1; j++) {
                strcpy(products[j].name, products[j+1].name);
                products[j].quantity = products[j+1].quantity;
            }
            numProducts--;
            return;
        }
    }
}

void displayProducts(Product* products, int numProducts) {
    for(int i=0; i<numProducts; i++) {
        printf("%s: %d\n", products[i].name, products[i].quantity);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Apples", 10);
    addProduct(products, numProducts, "Oranges", 20);
    addProduct(products, numProducts, "Bananas", 30);

    displayProducts(products, numProducts);

    removeProduct(products, numProducts, "Apples");

    displayProducts(products, numProducts);

    return 0;
}