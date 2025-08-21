//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_PRODUCT_NAME 50
#define MAX_PRODUCT_QTY 100

typedef struct {
    char name[MAX_PRODUCT_NAME];
    int quantity;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void addProduct(char* name, int qty) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    strncpy(products[num_products].name, name, MAX_PRODUCT_NAME);
    products[num_products].quantity = qty;
    num_products++;

    printf("Product added successfully.\n");
}

void updateProduct(int index, char* name, int qty) {
    if (index >= num_products || index < 0) {
        printf("Error: Invalid product index.\n");
        return;
    }

    strncpy(products[index].name, name, MAX_PRODUCT_NAME);
    products[index].quantity = qty;

    printf("Product updated successfully.\n");
}

void deleteProduct(int index) {
    if (index >= num_products || index < 0) {
        printf("Error: Invalid product index.\n");
        return;
    }

    num_products--;
    for (int i = index; i < num_products; i++) {
        products[i] = products[i+1];
    }

    printf("Product deleted successfully.\n");
}

void displayProducts() {
    printf("Product Name | Quantity\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s | %d\n", products[i].name, products[i].quantity);
    }
}

int main() {
    addProduct("Apple", 100);
    addProduct("Banana", 200);
    addProduct("Orange", 300);

    displayProducts();

    updateProduct(1, "Banana", 500);

    displayProducts();

    deleteProduct(2);

    displayProducts();

    return 0;
}