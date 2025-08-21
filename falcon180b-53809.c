//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int id;
    char name[MAX_SIZE];
    int quantity;
    float price;
} Product;

typedef struct {
    int size;
    int capacity;
    Product products[MAX_SIZE];
} Warehouse;

void initializeWarehouse(Warehouse* warehouse, int capacity) {
    warehouse->size = 0;
    warehouse->capacity = capacity;
}

int isFull(Warehouse* warehouse) {
    return warehouse->size == warehouse->capacity;
}

int isEmpty(Warehouse* warehouse) {
    return warehouse->size == 0;
}

void addProduct(Warehouse* warehouse, Product product) {
    if (isFull(warehouse)) {
        printf("Warehouse is full. Cannot add product.\n");
        return;
    }
    warehouse->products[warehouse->size] = product;
    warehouse->size++;
}

void removeProduct(Warehouse* warehouse, int id) {
    int i;
    for (i = 0; i < warehouse->size; i++) {
        if (warehouse->products[i].id == id) {
            warehouse->size--;
            break;
        }
    }
}

void displayProducts(Warehouse* warehouse) {
    int i;
    printf("ID\tName\tQuantity\tPrice\n");
    for (i = 0; i < warehouse->size; i++) {
        printf("%d\t%s\t%d\t%.2f\n", warehouse->products[i].id, warehouse->products[i].name, warehouse->products[i].quantity, warehouse->products[i].price);
    }
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse, 10);

    addProduct(&warehouse, (Product) {1, "Apple", 100, 0.5});
    addProduct(&warehouse, (Product) {2, "Banana", 50, 0.3});
    addProduct(&warehouse, (Product) {3, "Orange", 25, 0.2});

    displayProducts(&warehouse);

    removeProduct(&warehouse, 1);

    displayProducts(&warehouse);

    return 0;
}