//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PRODUCTS 100

typedef struct product {
    char name[50];
    float price;
    int quantity;
} Product;

Product products[MAX_PRODUCTS];
int productCount = 0;

void addProduct(const char* name, float price, int quantity) {
    Product newProduct;
    strcpy(newProduct.name, name);
    newProduct.price = price;
    newProduct.quantity = quantity;
    products[productCount++] = newProduct;
}

void removeProduct(int index) {
    if (index < 0 || index >= productCount) {
        printf("Invalid product index.\n");
        return;
    }
    memmove(&products[index], &products[index + 1], (productCount - index) * sizeof(Product));
    productCount--;
}

void displayProducts() {
    for (int i = 0; i < productCount; i++) {
        printf("%s, %f, %d\n", products[i].name, products[i].price, products[i].quantity);
    }
}

int main() {
    addProduct("Apple", 1.5, 10);
    addProduct("Banana", 0.5, 5);
    addProduct("Orange", 0.7, 8);

    displayProducts();

    removeProduct(1);

    displayProducts();

    return 0;
}