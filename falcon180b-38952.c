//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: calm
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
    int num_products;
} Warehouse;

void initWarehouse(Warehouse* warehouse) {
    warehouse->num_products = 0;
}

int addProduct(Warehouse* warehouse, const char* name, int quantity, float price) {
    if (warehouse->num_products >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full.\n");
        return -1;
    }

    Product product;
    strcpy(product.name, name);
    product.quantity = quantity;
    product.price = price;

    warehouse->products[warehouse->num_products++] = product;

    printf("Product added successfully.\n");
    return 0;
}

int removeProduct(Warehouse* warehouse, const char* name) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->num_products--;

            for (int j = i; j < warehouse->num_products; j++) {
                warehouse->products[j] = warehouse->products[j + 1];
            }

            printf("Product removed successfully.\n");
            return 0;
        }
    }

    printf("Product not found.\n");
    return -1;
}

int updateProduct(Warehouse* warehouse, const char* name, int quantity, float price) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i].quantity = quantity;
            warehouse->products[i].price = price;

            printf("Product updated successfully.\n");
            return 0;
        }
    }

    printf("Product not found.\n");
    return -1;
}

int displayProducts(Warehouse* warehouse) {
    if (warehouse->num_products == 0) {
        printf("Warehouse is empty.\n");
        return -1;
    }

    printf("Product Name\tQuantity\tPrice\n");

    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        printf("%s\t%d\t%.2f\n", warehouse->products[i].name, warehouse->products[i].quantity, warehouse->products[i].price);
    }

    return 0;
}

int main() {
    Warehouse warehouse;
    initWarehouse(&warehouse);

    addProduct(&warehouse, "Apple", 100, 1.00);
    addProduct(&warehouse, "Banana", 50, 0.50);
    addProduct(&warehouse, "Orange", 25, 0.75);

    displayProducts(&warehouse);

    removeProduct(&warehouse, "Banana");

    displayProducts(&warehouse);

    updateProduct(&warehouse, "Apple", 75, 0.80);

    displayProducts(&warehouse);

    return 0;
}