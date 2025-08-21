//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 100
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

int add_product(Warehouse* warehouse, const char* name, int quantity) {
    if (warehouse->num_products >= MAX_WAREHOUSE_SIZE) {
        return -1;
    }

    strncpy(warehouse->products[warehouse->num_products].name, name, MAX_PRODUCT_NAME_LENGTH);
    warehouse->products[warehouse->num_products].quantity = quantity;
    warehouse->num_products++;

    return 0;
}

int remove_product(Warehouse* warehouse, const char* name) {
    int i;

    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            memmove(&warehouse->products[i], &warehouse->products[i+1], (warehouse->num_products - i - 1) * sizeof(Product));
            warehouse->num_products--;
            return 0;
        }
    }

    return -1;
}

int update_product_quantity(Warehouse* warehouse, const char* name, int quantity) {
    int i;

    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i].quantity = quantity;
            return 0;
        }
    }

    return -1;
}

void print_warehouse_contents(const Warehouse* warehouse) {
    int i;

    printf("Warehouse Contents:\n");
    for (i = 0; i < warehouse->num_products; i++) {
        printf("%s: %d\n", warehouse->products[i].name, warehouse->products[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    initialize_warehouse(&warehouse);

    add_product(&warehouse, "Apples", 100);
    add_product(&warehouse, "Oranges", 200);
    add_product(&warehouse, "Bananas", 300);

    print_warehouse_contents(&warehouse);

    remove_product(&warehouse, "Apples");

    print_warehouse_contents(&warehouse);

    update_product_quantity(&warehouse, "Oranges", 150);

    print_warehouse_contents(&warehouse);

    return 0;
}