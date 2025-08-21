//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_PRODUCT_QUANTITY 1000
#define MAX_WAREHOUSE_SIZE 1000

typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    int num_products;
} Warehouse;

void initialize_warehouse(Warehouse* warehouse) {
    warehouse->num_products = 0;
}

int add_product(Warehouse* warehouse, const char* name, int quantity, float price) {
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

int remove_product(Warehouse* warehouse, const char* name) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            memmove(&warehouse->products[i], &warehouse->products[i + 1],
                    (warehouse->num_products - i - 1) * sizeof(Product));
            warehouse->num_products--;

            printf("Product removed successfully.\n");
            return 0;
        }
    }

    printf("Product not found.\n");
    return -1;
}

int update_product_quantity(Warehouse* warehouse, const char* name, int quantity) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i].quantity = quantity;

            printf("Product quantity updated successfully.\n");
            return 0;
        }
    }

    printf("Product not found.\n");
    return -1;
}

int main() {
    Warehouse warehouse;
    initialize_warehouse(&warehouse);

    add_product(&warehouse, "Apple", 100, 1.0);
    add_product(&warehouse, "Banana", 200, 0.5);

    remove_product(&warehouse, "Banana");

    update_product_quantity(&warehouse, "Apple", 50);

    return 0;
}