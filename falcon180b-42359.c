//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int quantity;
    double price;
} Product;

void addProduct(Product* products, int numProducts, char* name, char* description, int quantity, double price) {
    if (numProducts >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    strncpy(products[numProducts].name, name, MAX_NAME_LENGTH);
    strncpy(products[numProducts].description, description, MAX_DESCRIPTION_LENGTH);
    products[numProducts].quantity = quantity;
    products[numProducts].price = price;

    numProducts++;
}

void printProduct(Product product) {
    printf("Name: %s\n", product.name);
    printf("Description: %s\n", product.description);
    printf("Quantity: %d\n", product.quantity);
    printf("Price: $%.2f\n\n", product.price);
}

void printProducts(Product* products, int numProducts) {
    for (int i = 0; i < numProducts; i++) {
        printProduct(products[i]);
    }
}

void updateProduct(Product* products, int numProducts, int index, char* name, char* description, int quantity, double price) {
    if (index >= numProducts) {
        printf("Error: Invalid product index.\n");
        return;
    }

    strncpy(products[index].name, name, MAX_NAME_LENGTH);
    strncpy(products[index].description, description, MAX_DESCRIPTION_LENGTH);
    products[index].quantity = quantity;
    products[index].price = price;
}

void deleteProduct(Product* products, int* numProducts, int index) {
    if (index >= *numProducts) {
        printf("Error: Invalid product index.\n");
        return;
    }

    (*numProducts)--;
    for (int i = index; i < *numProducts; i++) {
        memcpy(&products[i], &products[i+1], sizeof(Product));
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, numProducts, "Apple", "Fresh and juicy apples", 100, 0.99);
    addProduct(products, numProducts, "Banana", "Ripe and sweet bananas", 50, 0.49);

    printProducts(products, numProducts);

    updateProduct(products, numProducts, 0, "Granny Smith Apples", "Tart and crisp apples", 75, 1.29);

    printProducts(products, numProducts);

    deleteProduct(products, &numProducts, 1);

    printProducts(products, numProducts);

    return 0;
}