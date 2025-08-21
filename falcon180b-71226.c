//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_SIZE 50

typedef struct {
    char name[MAX_PRODUCT_SIZE];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    int num_products;
} Warehouse;

void init_warehouse(Warehouse* w) {
    w->num_products = 0;
}

int add_product(Warehouse* w, Product p) {
    if (w->num_products >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full!\n");
        return -1;
    }

    w->products[w->num_products] = p;
    w->num_products++;

    return 0;
}

void print_warehouse(Warehouse w) {
    printf("Warehouse contains:\n");
    for (int i = 0; i < w.num_products; i++) {
        printf("%s: %d units at $%.2f each\n", w.products[i].name, w.products[i].quantity, w.products[i].price);
    }
}

int main() {
    Warehouse my_warehouse;
    init_warehouse(&my_warehouse);

    Product apple;
    strcpy(apple.name, "Apple");
    apple.quantity = 100;
    apple.price = 0.5;

    Product orange;
    strcpy(orange.name, "Orange");
    orange.quantity = 200;
    orange.price = 0.3;

    add_product(&my_warehouse, apple);
    add_product(&my_warehouse, orange);

    print_warehouse(my_warehouse);

    return 0;
}