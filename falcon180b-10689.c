//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_NAME_SIZE 50
#define MAX_PRODUCT_QUANTITY 1000

typedef struct {
    char name[MAX_PRODUCT_NAME_SIZE];
    int quantity;
} product_t;

typedef struct {
    product_t products[MAX_WAREHOUSE_SIZE];
    int num_products;
} warehouse_t;

void init_warehouse(warehouse_t *warehouse) {
    memset(warehouse, 0, sizeof(warehouse_t));
}

void add_product(warehouse_t *warehouse, const char *name, int quantity) {
    product_t product = {
       .name = strdup(name),
       .quantity = quantity
    };

    if (warehouse->num_products >= MAX_WAREHOUSE_SIZE) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    warehouse->products[warehouse->num_products++] = product;
}

void remove_product(warehouse_t *warehouse, const char *name) {
    for (int i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            free(warehouse->products[i].name);
            warehouse->products[i] = warehouse->products[--warehouse->num_products];
            return;
        }
    }

    printf("Error: Product not found.\n");
}

void print_products(warehouse_t *warehouse) {
    printf("Products in the warehouse:\n");
    for (int i = 0; i < warehouse->num_products; i++) {
        printf("%s - %d\n", warehouse->products[i].name, warehouse->products[i].quantity);
    }
}

int main() {
    warehouse_t warehouse;
    init_warehouse(&warehouse);

    add_product(&warehouse, "Apples", 100);
    add_product(&warehouse, "Oranges", 200);
    add_product(&warehouse, "Bananas", 300);

    print_products(&warehouse);

    remove_product(&warehouse, "Apples");

    print_products(&warehouse);

    return 0;
}