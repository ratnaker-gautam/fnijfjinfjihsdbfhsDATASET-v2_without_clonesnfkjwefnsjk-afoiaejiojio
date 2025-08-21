//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_PRODUCT_AMOUNT 100

typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int amount;
} Product;

typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    int productCount;
} Warehouse;

void initWarehouse(Warehouse* warehouse) {
    warehouse->productCount = 0;
}

int addProduct(Warehouse* warehouse, char* productName, int productAmount) {
    if (warehouse->productCount >= MAX_WAREHOUSE_SIZE) {
        printf("Error: Warehouse is full!\n");
        return -1;
    }

    Product* newProduct = &warehouse->products[warehouse->productCount];
    strncpy(newProduct->name, productName, MAX_PRODUCT_NAME_LENGTH);
    newProduct->amount = productAmount;

    warehouse->productCount++;

    printf("Product added successfully: %s (%d)\n", newProduct->name, newProduct->amount);
    return 0;
}

int removeProduct(Warehouse* warehouse, char* productName) {
    int productIndex = -1;

    for (int i = 0; i < warehouse->productCount; i++) {
        if (strcmp(warehouse->products[i].name, productName) == 0) {
            productIndex = i;
            break;
        }
    }

    if (productIndex == -1) {
        printf("Error: Product not found!\n");
        return -1;
    }

    warehouse->productCount--;

    printf("Product removed successfully: %s\n", productName);
    return 0;
}

int updateProductAmount(Warehouse* warehouse, char* productName, int newProductAmount) {
    int productIndex = -1;

    for (int i = 0; i < warehouse->productCount; i++) {
        if (strcmp(warehouse->products[i].name, productName) == 0) {
            productIndex = i;
            break;
        }
    }

    if (productIndex == -1) {
        printf("Error: Product not found!\n");
        return -1;
    }

    warehouse->products[productIndex].amount = newProductAmount;

    printf("Product amount updated successfully: %s (%d)\n", productName, newProductAmount);
    return 0;
}

int main() {
    Warehouse warehouse;
    initWarehouse(&warehouse);

    addProduct(&warehouse, "Apples", 100);
    addProduct(&warehouse, "Oranges", 200);
    addProduct(&warehouse, "Bananas", 300);

    removeProduct(&warehouse, "Apples");

    updateProductAmount(&warehouse, "Oranges", 150);

    return 0;
}