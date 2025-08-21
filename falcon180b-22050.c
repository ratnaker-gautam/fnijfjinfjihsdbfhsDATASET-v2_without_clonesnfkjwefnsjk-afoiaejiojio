//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} Product;

void addProduct(Product* products, int count, char* name, int quantity) {
    if (count >= MAX_PRODUCTS) {
        printf("Error: Too many products.\n");
        return;
    }

    strcpy(products[count].name, name);
    products[count].quantity = quantity;
    count++;
}

void removeProduct(Product* products, int count, char* name) {
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = 0;
            printf("Product %s removed.\n", name);
            return;
        }
    }

    printf("Product not found.\n");
}

void updateQuantity(Product* products, int count, char* name, int quantity) {
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            printf("Quantity of %s updated to %d.\n", name, quantity);
            return;
        }
    }

    printf("Product not found.\n");
}

void displayProducts(Product* products, int count) {
    int i;

    for (i = 0; i < count; i++) {
        printf("%s: %d\n", products[i].name, products[i].quantity);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int count = 0;

    addProduct(products, count, "Apple", 10);
    addProduct(products, count, "Banana", 20);
    addProduct(products, count, "Orange", 30);

    displayProducts(products, count);

    removeProduct(products, count, "Banana");

    displayProducts(products, count);

    updateQuantity(products, count, "Apple", 5);

    displayProducts(products, count);

    return 0;
}