//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} Product;

void addProduct(Product products[], int count, char name[], int quantity) {
    if (count == MAX_PRODUCTS) {
        printf("Error: Product limit reached.\n");
        return;
    }

    strcpy(products[count].name, name);
    products[count].quantity = quantity;
    count++;
}

void displayProducts(Product products[], int count) {
    printf("Product List:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - %d units\n", i+1, products[i].name, products[i].quantity);
    }
}

void searchProduct(Product products[], int count, char name[]) {
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(products[i].name, name) == 0) {
            printf("Product found: %s - %d units\n", products[i].name, products[i].quantity);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Product not found.\n");
    }
}

void updateQuantity(Product products[], int count, char name[], int quantity) {
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Product not found.\n");
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int count = 0;

    addProduct(products, count, "Apple", 50);
    addProduct(products, count, "Banana", 25);
    addProduct(products, count, "Orange", 75);

    displayProducts(products, count);

    searchProduct(products, count, "Orange");

    updateQuantity(products, count, "Banana", 30);

    displayProducts(products, count);

    return 0;
}