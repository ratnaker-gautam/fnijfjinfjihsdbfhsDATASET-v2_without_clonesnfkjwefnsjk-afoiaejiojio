//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char id[10];
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct {
    int capacity;
    int count;
    Product products[100];
} Warehouse;

void initializeWarehouse(Warehouse* warehouse) {
    warehouse->capacity = 100;
    warehouse->count = 0;
}

int isFull(Warehouse* warehouse) {
    if (warehouse->count >= warehouse->capacity) {
        return 1;
    } else {
        return 0;
    }
}

int isEmpty(Warehouse* warehouse) {
    if (warehouse->count == 0) {
        return 1;
    } else {
        return 0;
    }
}

int addProduct(Warehouse* warehouse, Product product) {
    if (isFull(warehouse)) {
        printf("Warehouse is full. Cannot add more products.\n");
        return 0;
    } else {
        warehouse->products[warehouse->count] = product;
        warehouse->count++;
        return 1;
    }
}

int removeProduct(Warehouse* warehouse, char* id) {
    int i;
    for (i = 0; i < warehouse->count; i++) {
        if (strcmp(warehouse->products[i].id, id) == 0) {
            warehouse->count--;
            return 1;
        }
    }
    printf("Product not found.\n");
    return 0;
}

int updateProduct(Warehouse* warehouse, char* id, int quantity) {
    int i;
    for (i = 0; i < warehouse->count; i++) {
        if (strcmp(warehouse->products[i].id, id) == 0) {
            warehouse->products[i].quantity += quantity;
            return 1;
        }
    }
    printf("Product not found.\n");
    return 0;
}

int viewInventory(Warehouse* warehouse) {
    int i;
    printf("ID\tName\tQuantity\tPrice\n");
    for (i = 0; i < warehouse->count; i++) {
        printf("%s\t%s\t%d\t%.2f\n", warehouse->products[i].id, warehouse->products[i].name, warehouse->products[i].quantity, warehouse->products[i].price);
    }
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);
    Product product1 = {"P1", "Product 1", 10, 5.00};
    Product product2 = {"P2", "Product 2", 20, 10.00};
    Product product3 = {"P3", "Product 3", 30, 15.00};

    addProduct(&warehouse, product1);
    addProduct(&warehouse, product2);
    addProduct(&warehouse, product3);

    viewInventory(&warehouse);

    removeProduct(&warehouse, "P1");

    viewInventory(&warehouse);

    updateProduct(&warehouse, "P2", 5);

    viewInventory(&warehouse);

    return 0;
}