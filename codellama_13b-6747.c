//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 256
#define MAX_DESCRIPTION_LENGTH 1024

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int quantity;
    float price;
} Product;

void addProduct(Product* products, int* numProducts, const char* name, const char* description, int quantity, float price) {
    if (*numProducts < MAX_PRODUCTS) {
        strcpy(products[*numProducts].name, name);
        strcpy(products[*numProducts].description, description);
        products[*numProducts].quantity = quantity;
        products[*numProducts].price = price;
        (*numProducts)++;
    } else {
        printf("Inventory is full, cannot add more products.\n");
    }
}

void updateProduct(Product* products, int numProducts, int index, const char* name, const char* description, int quantity, float price) {
    if (index >= 0 && index < numProducts) {
        strcpy(products[index].name, name);
        strcpy(products[index].description, description);
        products[index].quantity = quantity;
        products[index].price = price;
    } else {
        printf("Invalid index.\n");
    }
}

void removeProduct(Product* products, int* numProducts, int index) {
    if (index >= 0 && index < *numProducts) {
        products[index] = products[*numProducts - 1];
        (*numProducts)--;
    } else {
        printf("Invalid index.\n");
    }
}

void printProducts(Product* products, int numProducts) {
    for (int i = 0; i < numProducts; i++) {
        printf("%d. %s\n", i + 1, products[i].name);
        printf("    %s\n", products[i].description);
        printf("    Quantity: %d\n", products[i].quantity);
        printf("    Price: %f\n", products[i].price);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int numProducts = 0;

    addProduct(products, &numProducts, "Apple", "A juicy red fruit", 10, 1.50);
    addProduct(products, &numProducts, "Banana", "A yellow fruit", 5, 0.50);
    addProduct(products, &numProducts, "Cherry", "A sweet and juicy fruit", 3, 2.00);

    updateProduct(products, numProducts, 1, "Banana", "A yellow fruit that's good for you", 5, 0.75);
    updateProduct(products, numProducts, 2, "Cherry", "A sweet and juicy fruit that's good for you", 3, 2.50);

    removeProduct(products, &numProducts, 0);

    printProducts(products, numProducts);

    return 0;
}