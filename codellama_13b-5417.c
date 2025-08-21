//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

struct Product {
    char name[20];
    int quantity;
};

struct Warehouse {
    struct Product products[MAX_PRODUCTS];
    int num_products;
};

void init_warehouse(struct Warehouse *warehouse) {
    warehouse->num_products = 0;
}

void add_product(struct Warehouse *warehouse, char *name, int quantity) {
    if (warehouse->num_products >= MAX_PRODUCTS) {
        printf("Warehouse is full, unable to add more products.\n");
        return;
    }

    strcpy(warehouse->products[warehouse->num_products].name, name);
    warehouse->products[warehouse->num_products].quantity = quantity;
    warehouse->num_products++;
}

void remove_product(struct Warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->num_products--;
            memmove(&warehouse->products[i], &warehouse->products[i+1], sizeof(struct Product) * (warehouse->num_products - i));
            break;
        }
    }

    if (i == warehouse->num_products) {
        printf("Product not found in warehouse.\n");
    }
}

void print_warehouse(struct Warehouse *warehouse) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        printf("Product %s: %d\n", warehouse->products[i].name, warehouse->products[i].quantity);
    }
}

int main() {
    struct Warehouse warehouse;
    init_warehouse(&warehouse);

    add_product(&warehouse, "Apple", 10);
    add_product(&warehouse, "Banana", 20);
    add_product(&warehouse, "Orange", 30);

    remove_product(&warehouse, "Orange");

    print_warehouse(&warehouse);

    return 0;
}