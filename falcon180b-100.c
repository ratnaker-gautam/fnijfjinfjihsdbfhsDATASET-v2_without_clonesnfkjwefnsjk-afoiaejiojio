//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_PRODUCT_QUANTITY 1000

typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
} Product;

typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    int num_products;
} Warehouse;

void initialize_warehouse(Warehouse* warehouse) {
    warehouse->num_products = 0;
}

int add_product(Warehouse* warehouse, char* product_name, int product_quantity) {
    if (warehouse->num_products >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full!\n");
        return -1;
    }

    Product product;
    strcpy(product.name, product_name);
    product.quantity = product_quantity;

    warehouse->products[warehouse->num_products++] = product;
    return 0;
}

int remove_product(Warehouse* warehouse, char* product_name) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, product_name) == 0) {
            warehouse->num_products--;
            return 0;
        }
    }

    printf("Product not found!\n");
    return -1;
}

int update_product_quantity(Warehouse* warehouse, char* product_name, int new_quantity) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, product_name) == 0) {
            warehouse->products[i].quantity = new_quantity;
            return 0;
        }
    }

    printf("Product not found!\n");
    return -1;
}

void display_warehouse(Warehouse* warehouse) {
    printf("Warehouse Contents:\n");
    printf("--------------------\n");

    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        printf("%s - %d units\n", warehouse->products[i].name, warehouse->products[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    initialize_warehouse(&warehouse);

    add_product(&warehouse, "Apples", 100);
    add_product(&warehouse, "Oranges", 200);
    add_product(&warehouse, "Bananas", 300);

    display_warehouse(&warehouse);

    update_product_quantity(&warehouse, "Apples", 150);

    display_warehouse(&warehouse);

    remove_product(&warehouse, "Bananas");

    display_warehouse(&warehouse);

    return 0;
}