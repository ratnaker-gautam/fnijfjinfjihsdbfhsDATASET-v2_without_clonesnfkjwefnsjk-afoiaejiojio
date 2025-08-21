//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_SIZE];
    int size;
} Warehouse;

void initWarehouse(Warehouse *warehouse) {
    warehouse->size = 0;
}

int addProduct(Warehouse *warehouse, Product product) {
    if (warehouse->size == MAX_SIZE) {
        printf("Warehouse is full.\n");
        return -1;
    }
    warehouse->products[warehouse->size] = product;
    warehouse->size++;
    return 0;
}

int removeProduct(Warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->size--;
            return 0;
        }
    }
    printf("Product not found.\n");
    return -1;
}

int updateProductQuantity(Warehouse *warehouse, char *name, int quantity) {
    int i;
    for (i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i].quantity = quantity;
            return 0;
        }
    }
    printf("Product not found.\n");
    return -1;
}

void displayProducts(Warehouse *warehouse) {
    printf("Product\tQuantity\tPrice\n");
    int i;
    for (i = 0; i < warehouse->size; i++) {
        printf("%s\t%d\t%.2f\n", warehouse->products[i].name, warehouse->products[i].quantity, warehouse->products[i].price);
    }
}

int main() {
    Warehouse warehouse;
    initWarehouse(&warehouse);

    Product p1 = {"Product 1", 10, 5.00};
    Product p2 = {"Product 2", 5, 10.00};
    Product p3 = {"Product 3", 20, 2.50};

    addProduct(&warehouse, p1);
    addProduct(&warehouse, p2);
    addProduct(&warehouse, p3);

    displayProducts(&warehouse);

    updateProductQuantity(&warehouse, "Product 1", 15);

    displayProducts(&warehouse);

    removeProduct(&warehouse, "Product 3");

    displayProducts(&warehouse);

    return 0;
}