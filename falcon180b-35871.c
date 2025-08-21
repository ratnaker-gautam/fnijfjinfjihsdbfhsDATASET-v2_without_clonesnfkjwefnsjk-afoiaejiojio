//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_PRODUCT_QUANTITY 1000

typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    int num_products;
} Warehouse;

void init_warehouse(Warehouse *warehouse) {
    warehouse->num_products = 0;
}

void add_product(Warehouse *warehouse, const char *name, int quantity, float price) {
    if (warehouse->num_products >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }

    Product product;
    strncpy(product.name, name, MAX_PRODUCT_NAME_LENGTH);
    product.quantity = quantity;
    product.price = price;

    warehouse->products[warehouse->num_products++] = product;
}

void remove_product(Warehouse *warehouse, const char *name) {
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

void print_warehouse(const Warehouse *warehouse) {
    printf("Warehouse contents:\n");
    for (int i = 0; i < warehouse->num_products; i++) {
        printf("%s: %d units, $%.2f each\n", warehouse->products[i].name, warehouse->products[i].quantity, warehouse->products[i].price);
    }
}

int main() {
    srand(time(NULL));

    Warehouse warehouse;
    init_warehouse(&warehouse);

    add_product(&warehouse, "Apples", 100, 0.5);
    add_product(&warehouse, "Oranges", 200, 0.7);
    add_product(&warehouse, "Bananas", 300, 0.3);

    print_warehouse(&warehouse);

    remove_product(&warehouse, "Apples");

    print_warehouse(&warehouse);

    return 0;
}