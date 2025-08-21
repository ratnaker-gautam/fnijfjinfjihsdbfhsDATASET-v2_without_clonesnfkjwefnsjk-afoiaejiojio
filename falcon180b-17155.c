//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WAREHOUSE_SIZE 1000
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

Warehouse create_warehouse() {
    Warehouse w;
    w.num_products = 0;
    return w;
}

void add_product(Warehouse* w, const char* name, int quantity, float price) {
    if (w->num_products >= MAX_WAREHOUSE_SIZE) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    Product p;
    strcpy(p.name, name);
    p.quantity = quantity;
    p.price = price;

    w->products[w->num_products++] = p;
}

void remove_product(Warehouse* w, const char* name) {
    for (int i = 0; i < w->num_products; i++) {
        if (strcmp(w->products[i].name, name) == 0) {
            w->num_products--;
            for (int j = i; j < w->num_products; j++) {
                w->products[j] = w->products[j+1];
            }
            break;
        }
    }
}

void display_products(Warehouse w) {
    printf("Warehouse Contents:\n");
    for (int i = 0; i < w.num_products; i++) {
        printf("%s: %d units at $%.2f each\n", w.products[i].name, w.products[i].quantity, w.products[i].price);
    }
}

int main() {
    Warehouse my_warehouse = create_warehouse();

    add_product(&my_warehouse, "Apples", 100, 0.50);
    add_product(&my_warehouse, "Oranges", 50, 0.75);
    add_product(&my_warehouse, "Bananas", 25, 0.25);

    display_products(my_warehouse);

    remove_product(&my_warehouse, "Apples");

    display_products(my_warehouse);

    return 0;
}