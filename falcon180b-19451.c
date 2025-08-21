//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define MAX_NAME 50

typedef struct {
    int id;
    char name[MAX_NAME];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_SIZE];
    int num_products;
} Warehouse;

Warehouse init_warehouse() {
    Warehouse w;
    w.num_products = 0;
    return w;
}

void add_product(Warehouse* w, Product p) {
    if (w->num_products >= MAX_SIZE) {
        printf("Warehouse is full!\n");
        return;
    }
    w->products[w->num_products] = p;
    w->num_products++;
}

void remove_product(Warehouse* w, int id) {
    int i;
    for (i = 0; i < w->num_products; i++) {
        if (w->products[i].id == id) {
            w->num_products--;
            break;
        }
    }
}

void print_warehouse(Warehouse w) {
    int i;
    for (i = 0; i < w.num_products; i++) {
        printf("ID: %d, Name: %s, Quantity: %d, Price: %.2f\n", w.products[i].id, w.products[i].name, w.products[i].quantity, w.products[i].price);
    }
}

int main() {
    Warehouse w = init_warehouse();
    add_product(&w, (Product) {1, "Apple", 100, 0.5});
    add_product(&w, (Product) {2, "Banana", 200, 0.3});
    print_warehouse(w);
    remove_product(&w, 1);
    print_warehouse(w);
    return 0;
}