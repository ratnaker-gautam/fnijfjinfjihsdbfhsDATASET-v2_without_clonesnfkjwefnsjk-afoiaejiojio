//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100
#define MAX_PRICE_LENGTH 10
#define MAX_QUANTITY_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    char price[MAX_PRICE_LENGTH];
    char quantity[MAX_QUANTITY_LENGTH];
} Product;

void addProduct(Product* products, int numProducts, char* name, char* description, char* price, char* quantity) {
    strncpy(products[numProducts].name, name, MAX_NAME_LENGTH);
    strncpy(products[numProducts].description, description, MAX_DESCRIPTION_LENGTH);
    strncpy(products[numProducts].price, price, MAX_PRICE_LENGTH);
    strncpy(products[numProducts].quantity, quantity, MAX_QUANTITY_LENGTH);
    numProducts++;
}

void displayProduct(Product product) {
    printf("Name: %s\n", product.name);
    printf("Description: %s\n", product.description);
    printf("Price: $%s\n", product.price);
    printf("Quantity: %s\n\n", product.quantity);
}

void displayProducts(Product* products, int numProducts) {
    for (int i = 0; i < numProducts; i++) {
        displayProduct(products[i]);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Widget", "A useful tool for any job", "9.99", "100");
    addProduct(products, numProducts, "Gizmo", "A nifty gadget for all occasions", "19.99", "50");
    addProduct(products, numProducts, "Doodad", "A thingamajig you can't live without", "29.99", "25");

    displayProducts(products, numProducts);

    return 0;
}