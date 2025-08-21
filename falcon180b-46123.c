//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_PRODUCT_SIZE 50

typedef struct {
    char name[MAX_PRODUCT_SIZE];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    int size;
} Warehouse;

void initializeWarehouse(Warehouse* warehouse) {
    warehouse->size = 0;
}

int addProduct(Warehouse* warehouse, Product product) {
    if (warehouse->size >= MAX_WAREHOUSE_SIZE) {
        return -1;
    }

    strcpy(warehouse->products[warehouse->size].name, product.name);
    warehouse->products[warehouse->size].quantity = product.quantity;
    warehouse->products[warehouse->size].price = product.price;

    warehouse->size++;
    return 0;
}

int removeProduct(Warehouse* warehouse, char* productName) {
    int i;

    for (i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->products[i].name, productName) == 0) {
            warehouse->size--;

            while (i < warehouse->size) {
                warehouse->products[i] = warehouse->products[i+1];
                i++;
            }

            return 0;
        }
    }

    return -1;
}

int updateProductQuantity(Warehouse* warehouse, char* productName, int newQuantity) {
    int i;

    for (i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->products[i].name, productName) == 0) {
            warehouse->products[i].quantity = newQuantity;
            return 0;
        }
    }

    return -1;
}

int updateProductPrice(Warehouse* warehouse, char* productName, float newPrice) {
    int i;

    for (i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->products[i].name, productName) == 0) {
            warehouse->products[i].price = newPrice;
            return 0;
        }
    }

    return -1;
}

void displayProducts(Warehouse* warehouse) {
    int i;

    for (i = 0; i < warehouse->size; i++) {
        printf("Name: %s\nQuantity: %d\nPrice: %.2f\n", warehouse->products[i].name, warehouse->products[i].quantity, warehouse->products[i].price);
    }
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);

    addProduct(&warehouse, (Product) {"Apple", 100, 1.00});
    addProduct(&warehouse, (Product) {"Banana", 50, 0.50});
    addProduct(&warehouse, (Product) {"Orange", 25, 0.75});

    displayProducts(&warehouse);

    updateProductQuantity(&warehouse, "Apple", 75);
    updateProductPrice(&warehouse, "Banana", 0.60);

    displayProducts(&warehouse);

    removeProduct(&warehouse, "Orange");

    displayProducts(&warehouse);

    return 0;
}