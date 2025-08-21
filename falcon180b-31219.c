//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_SIZE 50
#define MAX_DESCRIPTION_SIZE 100
#define MAX_PRICE_SIZE 10
#define MAX_QUANTITY_SIZE 10

typedef struct {
    char name[MAX_NAME_SIZE];
    char description[MAX_DESCRIPTION_SIZE];
    char price[MAX_PRICE_SIZE];
    int quantity;
} Product;

void addProduct(Product *products, int numProducts, char *name, char *description, char *price, int quantity) {
    if (numProducts >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    strcpy(products[numProducts].name, name);
    strcpy(products[numProducts].description, description);
    strcpy(products[numProducts].price, price);
    products[numProducts].quantity = quantity;
    numProducts++;
}

void removeProduct(Product *products, int numProducts, char *name) {
    int i;

    for (i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            memset(&products[i], 0, sizeof(Product));
            numProducts--;
            break;
        }
    }
}

void printProductList(Product *products, int numProducts) {
    int i;

    for (i = 0; i < numProducts; i++) {
        printf("Name: %s\n", products[i].name);
        printf("Description: %s\n", products[i].description);
        printf("Price: $%s\n", products[i].price);
        printf("Quantity: %d\n\n", products[i].quantity);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Apple", "Fresh and juicy apple.", "1.99", 100);
    addProduct(products, numProducts, "Banana", "Sweet and ripe banana.", "0.99", 50);
    addProduct(products, numProducts, "Orange", "Tangy and refreshing orange.", "0.89", 200);

    printProductList(products, numProducts);

    removeProduct(products, numProducts, "Banana");

    printProductList(products, numProducts);

    return 0;
}