//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: sophisticated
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

void addProduct(char name[], int quantity, double price) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (products[i].name[0] == '\0') {
            strcpy(products[i].name, name);
            products[i].quantity = quantity;
            products[i].price = price;
            return;
        }
    }

    printf("Error: Inventory is full.\n");
}

void removeProduct(char name[]) {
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

void updateQuantity(char name, int quantity) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Product not found.\n");
}

void printInventory() {
    printf("Inventory:\n");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (products[i].name[0] != '\0') {
            printf("%s: %d, $%.2lf\n", products[i].name, products[i].quantity, products[i].price);
        }
    }
}

int main() {
    addProduct("Acetaminophen", 10, 2.50);
    addProduct("Ibuprofen", 5, 2.25);
    addProduct("Tylenol", 15, 2.75);

    printInventory();

    removeProduct("Ibuprofen");

    printInventory();

    updateQuantity("Acetaminophen", 20);

    printInventory();

    return 0;
}