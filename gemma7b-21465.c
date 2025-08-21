//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

typedef struct Product {
    char name[50];
    int quantity;
    double price;
} Product;

Product products[MAX_PRODUCTS];

void addProduct(char *name, int quantity, double price) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (products[i].name[0] == '\0') {
            strcpy(products[i].name, name);
            products[i].quantity = quantity;
            products[i].price = price;
            return;
        }
    }

    printf("Error: Inventory full.\n");
}

void removeProduct(char *name) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].name[0] = '\0';
            products[i].quantity = 0;
            products[i].price = 0.0;
            return;
        }
    }

    printf("Error: Product not found.\n");
}

void updateQuantity(char *name, int quantity) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Product not found.\n");
}

int main() {
    addProduct("Aspirin", 10, 2.5);
    addProduct("Tylenol", 20, 3.0);
    addProduct("Ibuprofen", 15, 2.2);

    removeProduct("Tylenol");

    updateQuantity("Aspirin", 12);

    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (products[i].name[0] != '\0') {
            printf("%s: %d, $%.2lf\n", products[i].name, products[i].quantity, products[i].price);
        }
    }

    return 0;
}