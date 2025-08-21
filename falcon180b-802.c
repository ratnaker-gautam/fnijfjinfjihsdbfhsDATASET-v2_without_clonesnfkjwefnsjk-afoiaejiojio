//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

struct product {
    char name[50];
    int id;
    int quantity;
    float price;
};

void addProduct(struct product* products, int size, int id, char* name, int quantity, float price) {
    if (size >= MAX_PRODUCTS) {
        printf("Product inventory is full.\n");
        return;
    }

    strcpy(products[size].name, name);
    products[size].id = id;
    products[size].quantity = quantity;
    products[size].price = price;

    printf("Product added successfully.\n");
}

void removeProduct(struct product* products, int size, int id) {
    int i;
    for (i = 0; i < size; i++) {
        if (products[i].id == id) {
            memmove(&products[i], &products[i+1], (size - i - 1) * sizeof(struct product));
            size--;
            printf("Product removed successfully.\n");
            return;
        }
    }
    printf("Product not found.\n");
}

void updateProduct(struct product* products, int size, int id, char* name, int quantity, float price) {
    int i;
    for (i = 0; i < size; i++) {
        if (products[i].id == id) {
            strcpy(products[i].name, name);
            products[i].quantity = quantity;
            products[i].price = price;
            printf("Product updated successfully.\n");
            return;
        }
    }
    printf("Product not found.\n");
}

void displayProducts(struct product* products, int size) {
    printf("Product ID\tProduct Name\tQuantity\tPrice\n");
    int i;
    for (i = 0; i < size; i++) {
        printf("%d\t%s\t%d\t%.2f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
    }
}

int main() {
    struct product products[MAX_PRODUCTS];
    int size = 0;

    addProduct(products, size, 1, "Apple", 100, 0.50);
    addProduct(products, size, 2, "Banana", 200, 0.25);
    addProduct(products, size, 3, "Orange", 300, 0.75);

    displayProducts(products, size);

    removeProduct(products, size, 2);

    displayProducts(products, size);

    updateProduct(products, size, 1, "Red Apple", 150, 0.60);

    displayProducts(products, size);

    return 0;
}