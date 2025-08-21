//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 32
#define MAX_PRODUCTS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} Product;

typedef struct {
    Product products[MAX_PRODUCTS];
    int num_products;
} Warehouse;

void add_product(Warehouse *warehouse, char *name, int quantity) {
    if (warehouse->num_products >= MAX_PRODUCTS) {
        printf("Warehouse is full.\n");
        return;
    }
    strcpy(warehouse->products[warehouse->num_products].name, name);
    warehouse->products[warehouse->num_products].quantity = quantity;
    warehouse->num_products++;
}

void remove_product(Warehouse *warehouse, char *name) {
    for (int i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->num_products--;
            for (int j = i; j < warehouse->num_products; j++) {
                warehouse->products[j] = warehouse->products[j + 1];
            }
            break;
        }
    }
}

void update_product_quantity(Warehouse *warehouse, char *name, int quantity) {
    for (int i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i].quantity = quantity;
            break;
        }
    }
}

void print_warehouse(Warehouse *warehouse) {
    for (int i = 0; i < warehouse->num_products; i++) {
        printf("%s: %d\n", warehouse->products[i].name, warehouse->products[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    warehouse.num_products = 0;

    add_product(&warehouse, "Apple", 10);
    add_product(&warehouse, "Banana", 20);
    add_product(&warehouse, "Orange", 30);

    remove_product(&warehouse, "Orange");
    update_product_quantity(&warehouse, "Apple", 15);

    print_warehouse(&warehouse);

    return 0;
}