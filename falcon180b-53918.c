//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_SIZE 100

typedef struct {
    char name[MAX_PRODUCT_SIZE];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    int num_products;
} Warehouse;

void init_warehouse(Warehouse* warehouse) {
    warehouse->num_products = 0;
}

int add_product(Warehouse* warehouse, const char* name, int quantity, float price) {
    if (warehouse->num_products >= MAX_WAREHOUSE_SIZE) {
        printf("Error: Warehouse is full.\n");
        return -1;
    }

    Product product;
    strcpy(product.name, name);
    product.quantity = quantity;
    product.price = price;

    warehouse->products[warehouse->num_products++] = product;
    return 0;
}

int remove_product(Warehouse* warehouse, const char* name) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->num_products--;
            memmove(&warehouse->products[i], &warehouse->products[i + 1],
                    sizeof(Product) * (warehouse->num_products - i));
            return 0;
        }
    }

    printf("Error: Product not found.\n");
    return -1;
}

int update_product(Warehouse* warehouse, const char* name, int quantity, float price) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i].quantity = quantity;
            warehouse->products[i].price = price;
            return 0;
        }
    }

    printf("Error: Product not found.\n");
    return -1;
}

int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);

    add_product(&warehouse, "Product 1", 10, 1.0);
    add_product(&warehouse, "Product 2", 20, 2.0);
    add_product(&warehouse, "Product 3", 30, 3.0);

    remove_product(&warehouse, "Product 1");

    update_product(&warehouse, "Product 2", 25, 2.5);

    return 0;
}