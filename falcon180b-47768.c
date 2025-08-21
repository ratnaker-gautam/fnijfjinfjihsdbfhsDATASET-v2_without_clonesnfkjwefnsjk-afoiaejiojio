//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_NAME_SIZE 50
#define MAX_PRODUCT_QUANTITY 100

typedef struct {
    char name[MAX_PRODUCT_NAME_SIZE];
    int quantity;
} Product;

typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    int size;
} Warehouse;

void initializeWarehouse(Warehouse* warehouse) {
    warehouse->size = 0;
}

int addProduct(Warehouse* warehouse, char* name, int quantity) {
    if (warehouse->size >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full.\n");
        return -1;
    }

    Product product;
    strcpy(product.name, name);
    product.quantity = quantity;

    warehouse->products[warehouse->size++] = product;
    return 0;
}

int removeProduct(Warehouse* warehouse, char* name) {
    int i;
    for (i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->size--;
            for (int j = i; j < warehouse->size; j++) {
                warehouse->products[j] = warehouse->products[j + 1];
            }
            return 0;
        }
    }

    printf("Product not found.\n");
    return -1;
}

int viewInventory(Warehouse* warehouse) {
    printf("Warehouse inventory:\n");
    printf("---------------------\n");

    int i;
    for (i = 0; i < warehouse->size; i++) {
        printf("%s: %d\n", warehouse->products[i].name, warehouse->products[i].quantity);
    }

    printf("\n");
    return 0;
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);

    addProduct(&warehouse, "Apples", 100);
    addProduct(&warehouse, "Oranges", 200);
    addProduct(&warehouse, "Bananas", 50);

    viewInventory(&warehouse);

    removeProduct(&warehouse, "Apples");

    viewInventory(&warehouse);

    return 0;
}