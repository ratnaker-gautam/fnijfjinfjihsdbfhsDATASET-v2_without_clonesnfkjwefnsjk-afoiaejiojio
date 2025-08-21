//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_SIZE 100

typedef struct {
    int id;
    char name[50];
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

int addProduct(Warehouse* warehouse, Product product) {
    if (warehouse->num_products >= MAX_WAREHOUSE_SIZE) {
        return -1;
    }

    warehouse->products[warehouse->num_products++] = product;
    return 0;
}

int removeProduct(Warehouse* warehouse, int productId) {
    int i;

    for (i = 0; i < warehouse->num_products; i++) {
        if (warehouse->products[i].id == productId) {
            memmove(&warehouse->products[i], &warehouse->products[i + 1],
                    (warehouse->num_products - i - 1) * sizeof(Product));
            warehouse->num_products--;
            return 0;
        }
    }

    return -1;
}

int updateProductQuantity(Warehouse* warehouse, int productId, int newQuantity) {
    int i;

    for (i = 0; i < warehouse->num_products; i++) {
        if (warehouse->products[i].id == productId) {
            warehouse->products[i].quantity = newQuantity;
            return 0;
        }
    }

    return -1;
}

int getProductById(Warehouse* warehouse, int productId, Product* product) {
    int i;

    for (i = 0; i < warehouse->num_products; i++) {
        if (warehouse->products[i].id == productId) {
            *product = warehouse->products[i];
            return 0;
        }
    }

    return -1;
}

int getTotalValue(Warehouse* warehouse) {
    int i;
    float totalValue = 0;

    for (i = 0; i < warehouse->num_products; i++) {
        totalValue += warehouse->products[i].price * warehouse->products[i].quantity;
    }

    return totalValue;
}

void printProductList(Warehouse* warehouse) {
    int i;

    for (i = 0; i < warehouse->num_products; i++) {
        printf("%d. %s - %d units - $%.2f\n", i + 1, warehouse->products[i].name,
               warehouse->products[i].quantity, warehouse->products[i].price);
    }
}

int main() {
    Warehouse warehouse;
    initWarehouse(&warehouse);

    Product product1 = {1, "Apple", 100, 0.50};
    Product product2 = {2, "Banana", 200, 0.25};
    Product product3 = {3, "Orange", 300, 0.75};

    addProduct(&warehouse, product1);
    addProduct(&warehouse, product2);
    addProduct(&warehouse, product3);

    printProductList(&warehouse);

    updateProductQuantity(&warehouse, 1, 150);

    printProductList(&warehouse);

    removeProduct(&warehouse, 3);

    printProductList(&warehouse);

    printf("Total value: $%.2f\n", getTotalValue(&warehouse));

    return 0;
}