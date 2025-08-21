//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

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

bool add_product(Warehouse* w, const char* name, int quantity, float price) {
    if (w->num_products >= MAX_WAREHOUSE_SIZE) {
        return false;
    }

    Product p = {
       .name = name,
       .quantity = quantity,
       .price = price
    };

    w->products[w->num_products++] = p;

    return true;
}

bool remove_product(Warehouse* w, const char* name) {
    for (int i = 0; i < w->num_products; i++) {
        if (strcmp(w->products[i].name, name) == 0) {
            for (int j = i; j < w->num_products - 1; j++) {
                w->products[j] = w->products[j + 1];
            }

            w->num_products--;

            return true;
        }
    }

    return false;
}

bool update_product(Warehouse* w, const char* name, int quantity, float price) {
    for (int i = 0; i < w->num_products; i++) {
        if (strcmp(w->products[i].name, name) == 0) {
            w->products[i].quantity = quantity;
            w->products[i].price = price;

            return true;
        }
    }

    return false;
}

void print_products(Warehouse* w) {
    for (int i = 0; i < w->num_products; i++) {
        printf("%s - %d units - $%.2f\n", w->products[i].name, w->products[i].quantity, w->products[i].price);
    }
}

int main() {
    Warehouse w;
    init_warehouse(&w);

    add_product(&w, "Apples", 100, 0.50);
    add_product(&w, "Oranges", 50, 0.75);
    add_product(&w, "Bananas", 200, 0.25);

    print_products(&w);

    remove_product(&w, "Apples");

    print_products(&w);

    update_product(&w, "Bananas", 150, 0.30);

    print_products(&w);

    return 0;
}