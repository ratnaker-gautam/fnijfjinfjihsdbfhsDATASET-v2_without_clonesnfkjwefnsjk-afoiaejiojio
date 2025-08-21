//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000000
#define MAX_PRODUCT_SIZE 100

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

int add_product(Warehouse* w, const char* name, int quantity, float price) {
    if (w->num_products >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full. Cannot add more products.\n");
        return -1;
    }

    Product p = {
       .name = name,
       .quantity = quantity,
       .price = price
    };

    w->products[w->num_products++] = p;

    printf("Product '%s' added to warehouse.\n", name);
    return 0;
}

int remove_product(Warehouse* w, const char* name) {
    int i;
    for (i = 0; i < w->num_products; i++) {
        if (strcmp(w->products[i].name, name) == 0) {
            w->num_products--;
            memmove(&w->products[i], &w->products[i+1], (w->num_products - i) * sizeof(Product));
            printf("Product '%s' removed from warehouse.\n", name);
            return 0;
        }
    }

    printf("Product not found in warehouse.\n");
    return -1;
}

int update_product(Warehouse* w, const char* name, int quantity, float price) {
    int i;
    for (i = 0; i < w->num_products; i++) {
        if (strcmp(w->products[i].name, name) == 0) {
            w->products[i].quantity = quantity;
            w->products[i].price = price;
            printf("Product '%s' updated in warehouse.\n", name);
            return 0;
        }
    }

    printf("Product not found in warehouse.\n");
    return -1;
}

int main() {
    Warehouse w;
    init_warehouse(&w);

    add_product(&w, "Roses", 100, 10.0);
    add_product(&w, "Chocolates", 50, 5.0);
    add_product(&w, "Teddy Bear", 20, 20.0);

    remove_product(&w, "Teddy Bear");

    update_product(&w, "Roses", 200, 15.0);

    return 0;
}