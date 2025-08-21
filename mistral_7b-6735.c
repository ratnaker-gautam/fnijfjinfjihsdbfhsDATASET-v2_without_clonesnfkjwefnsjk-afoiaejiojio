//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_QUANTITY 50

typedef struct Product {
    char name[50];
    int stock;
} Product;

Product warehouse[MAX_PRODUCTS];

void addProduct(char* name, int quantity) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (warehouse[i].stock == 0) {
            strcpy(warehouse[i].name, name);
            warehouse[i].stock = quantity;
            break;
        }
    }
}

void removeProduct(char* name) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            warehouse[i].stock = 0;
            break;
        }
    }
}

void displayInventory() {
    printf("Product Name\tStock\n");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (warehouse[i].stock > 0) {
            printf("%s\t\t%d\n", warehouse[i].name, warehouse[i].stock);
        }
    }
}

int main() {
    addProduct("Apple", 20);
    addProduct("Banana", 30);
    addProduct("Orange", 15);

    displayInventory();

    removeProduct("Apple");

    displayInventory();

    return 0;
}