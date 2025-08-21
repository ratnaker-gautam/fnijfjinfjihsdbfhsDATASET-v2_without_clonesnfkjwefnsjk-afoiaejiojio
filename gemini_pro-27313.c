//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WAREHOUSE_SIZE 1000
#define SKU_SIZE 10

typedef struct {
    char sku[SKU_SIZE];
    int quantity;
    float price;
} product;

typedef struct {
    product products[WAREHOUSE_SIZE];
    int count;
} warehouse;

bool paranoid_init_warehouse(warehouse *w) {
    for (int i = 0; i < WAREHOUSE_SIZE; i++) {
        w->products[i].sku[0] = '\0';
        w->products[i].quantity = 0;
        w->products[i].price = 0.0;
    }
    w->count = 0;
    return true;
}

bool paranoid_add_product(warehouse *w, const char *sku, int quantity, float price) {
    for (int i = 0; i < WAREHOUSE_SIZE; i++) {
        if (w->products[i].sku[0] == '\0') {
            strncpy(w->products[i].sku, sku, SKU_SIZE - 1);
            w->products[i].quantity = quantity;
            w->products[i].price = price;
            w->count++;
            return true;
        }
    }
    return false;
}

bool paranoid_remove_product(warehouse *w, const char *sku) {
    for (int i = 0; i < WAREHOUSE_SIZE; i++) {
        if (strcmp(w->products[i].sku, sku) == 0) {
            w->products[i].sku[0] = '\0';
            w->products[i].quantity = 0;
            w->products[i].price = 0.0;
            w->count--;
            return true;
        }
    }
    return false;
}

bool paranoid_get_product(warehouse *w, const char *sku, product *p) {
    for (int i = 0; i < WAREHOUSE_SIZE; i++) {
        if (strcmp(w->products[i].sku, sku) == 0) {
            *p = w->products[i];
            return true;
        }
    }
    return false;
}

int main() {
    warehouse w;
    paranoid_init_warehouse(&w);
    paranoid_add_product(&w, "ABC123", 10, 10.0);
    paranoid_add_product(&w, "DEF456", 20, 20.0);
    paranoid_add_product(&w, "GHI789", 30, 30.0);
    product p;
    paranoid_get_product(&w, "ABC123", &p);
    printf("Product: %s, Quantity: %d, Price: %.2f\n", p.sku, p.quantity, p.price);
    paranoid_remove_product(&w, "ABC123");
    return 0;
}