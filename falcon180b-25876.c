//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_PRODUCT_QUANTITY 1000

typedef struct {
    char product_name[MAX_PRODUCT_NAME_LENGTH];
    int product_quantity;
} Product;

typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    int number_of_products;
} Warehouse;

void initialize_warehouse(Warehouse* warehouse) {
    warehouse->number_of_products = 0;
}

void add_product(Warehouse* warehouse, char* product_name, int product_quantity) {
    if (warehouse->number_of_products >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full. Cannot add more products.\n");
        return;
    }

    Product product;
    strcpy(product.product_name, product_name);
    product.product_quantity = product_quantity;

    int index = warehouse->number_of_products;
    warehouse->products[index] = product;
    warehouse->number_of_products++;

    printf("Product '%s' added to warehouse.\n", product_name);
}

void remove_product(Warehouse* warehouse, char* product_name) {
    for (int i = 0; i < warehouse->number_of_products; i++) {
        if (strcmp(warehouse->products[i].product_name, product_name) == 0) {
            warehouse->number_of_products--;

            if (i!= warehouse->number_of_products) {
                Product temp = warehouse->products[i];
                warehouse->products[i] = warehouse->products[warehouse->number_of_products];
                warehouse->products[warehouse->number_of_products] = temp;
            }

            printf("Product '%s' removed from warehouse.\n", product_name);
            return;
        }
    }

    printf("Product '%s' not found in warehouse.\n", product_name);
}

void display_warehouse(Warehouse* warehouse) {
    printf("Warehouse Contents:\n");
    for (int i = 0; i < warehouse->number_of_products; i++) {
        printf("Product Name: %s\nProduct Quantity: %d\n", warehouse->products[i].product_name, warehouse->products[i].product_quantity);
    }
}

int main() {
    Warehouse warehouse;
    initialize_warehouse(&warehouse);

    add_product(&warehouse, "Apples", 100);
    add_product(&warehouse, "Oranges", 200);
    add_product(&warehouse, "Bananas", 300);

    display_warehouse(&warehouse);

    remove_product(&warehouse, "Apples");

    display_warehouse(&warehouse);

    return 0;
}