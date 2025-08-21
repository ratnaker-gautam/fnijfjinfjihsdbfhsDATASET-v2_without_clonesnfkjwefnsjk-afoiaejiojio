//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int quantity;
    float price;
} Product;

void addProduct(Product *products, int numProducts, char *name, char *description, int quantity, float price) {
    if (numProducts >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }
    strcpy(products[numProducts].name, name);
    strcpy(products[numProducts].description, description);
    products[numProducts].quantity = quantity;
    products[numProducts].price = price;
    numProducts++;
}

void printProduct(Product product) {
    printf("Name: %s\n", product.name);
    printf("Description: %s\n", product.description);
    printf("Quantity: %d\n", product.quantity);
    printf("Price: $%.2f\n", product.price);
}

void printAllProducts(Product *products, int numProducts) {
    for (int i = 0; i < numProducts; i++) {
        printProduct(products[i]);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Apple", "A juicy and delicious fruit.", 50, 0.50);
    addProduct(products, numProducts, "Banana", "A yellow fruit with a sweet taste.", 100, 0.25);
    addProduct(products, numProducts, "Orange", "A citrus fruit with a tangy flavor.", 25, 0.75);

    printAllProducts(products, numProducts);

    return 0;
}