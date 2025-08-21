//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_PRODUCTS];
    int num_products;
} Warehouse;

void init_warehouse(Warehouse* warehouse) {
    warehouse->num_products = 0;
}

void add_product(Warehouse* warehouse, const char* name, int quantity, float price) {
    if (warehouse->num_products >= MAX_PRODUCTS) {
        printf("Warehouse is full, unable to add product.\n");
        return;
    }

    strcpy(warehouse->products[warehouse->num_products].name, name);
    warehouse->products[warehouse->num_products].quantity = quantity;
    warehouse->products[warehouse->num_products].price = price;
    warehouse->num_products++;
}

void remove_product(Warehouse* warehouse, const char* name) {
    for (int i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i] = warehouse->products[warehouse->num_products - 1];
            warehouse->num_products--;
            return;
        }
    }

    printf("Product not found in warehouse.\n");
}

void print_warehouse(Warehouse* warehouse) {
    printf("Warehouse: %d products\n", warehouse->num_products);
    for (int i = 0; i < warehouse->num_products; i++) {
        printf("Product %d: %s (%d, %.2f)\n", i + 1, warehouse->products[i].name, warehouse->products[i].quantity, warehouse->products[i].price);
    }
}

int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);

    add_product(&warehouse, "Apple", 10, 2.50);
    add_product(&warehouse, "Banana", 5, 1.50);
    add_product(&warehouse, "Orange", 3, 3.00);

    remove_product(&warehouse, "Banana");

    print_warehouse(&warehouse);

    return 0;
}