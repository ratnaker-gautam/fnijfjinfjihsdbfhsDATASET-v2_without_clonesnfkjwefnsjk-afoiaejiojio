//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_QUANTITY 1000

typedef struct {
    char productName[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
} product;

typedef struct {
    product products[MAX_WAREHOUSE_SIZE];
    int numOfProducts;
} warehouse;

void initializeWarehouse(warehouse* w) {
    w->numOfProducts = 0;
}

int addProduct(warehouse* w, char* productName, int quantity) {
    if (w->numOfProducts >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full.\n");
        return -1;
    }
    strcpy(w->products[w->numOfProducts].productName, productName);
    w->products[w->numOfProducts].quantity = quantity;
    w->numOfProducts++;
    return 0;
}

int removeProduct(warehouse* w, char* productName) {
    int i;
    for (i = 0; i < w->numOfProducts; i++) {
        if (strcmp(w->products[i].productName, productName) == 0) {
            w->numOfProducts--;
            return 0;
        }
    }
    printf("Product not found.\n");
    return -1;
}

int updateProductQuantity(warehouse* w, char* productName, int quantity) {
    int i;
    for (i = 0; i < w->numOfProducts; i++) {
        if (strcmp(w->products[i].productName, productName) == 0) {
            w->products[i].quantity = quantity;
            return 0;
        }
    }
    printf("Product not found.\n");
    return -1;
}

int displayProducts(warehouse* w) {
    int i;
    for (i = 0; i < w->numOfProducts; i++) {
        printf("Product Name: %s, Quantity: %d\n", w->products[i].productName, w->products[i].quantity);
    }
}

int main() {
    warehouse w;
    initializeWarehouse(&w);
    addProduct(&w, "Apple", 50);
    addProduct(&w, "Orange", 100);
    addProduct(&w, "Banana", 25);
    displayProducts(&w);
    removeProduct(&w, "Banana");
    displayProducts(&w);
    updateProductQuantity(&w, "Apple", 75);
    displayProducts(&w);
    return 0;
}