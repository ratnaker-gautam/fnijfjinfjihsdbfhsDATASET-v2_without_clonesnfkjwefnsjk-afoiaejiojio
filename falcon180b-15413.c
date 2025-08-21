//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_SIZE 100

typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    int num_products;
} Warehouse;

Warehouse init_warehouse() {
    Warehouse w;
    w.num_products = 0;
    return w;
}

void add_product(Warehouse *w, Product p) {
    if (w->num_products >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full. Cannot add more products.\n");
        return;
    }
    w->products[w->num_products++] = p;
}

void display_products(Warehouse w) {
    printf("Warehouse Contents:\n");
    for (int i = 0; i < w.num_products; i++) {
        printf("%s - %d units - $%.2f\n", w.products[i].name, w.products[i].quantity, w.products[i].price);
    }
}

int main() {
    Warehouse w = init_warehouse();
    Product p1 = {"Apple", 100, 0.50};
    Product p2 = {"Banana", 50, 0.25};
    Product p3 = {"Orange", 200, 0.75};

    add_product(&w, p1);
    add_product(&w, p2);
    add_product(&w, p3);

    display_products(w);

    return 0;
}