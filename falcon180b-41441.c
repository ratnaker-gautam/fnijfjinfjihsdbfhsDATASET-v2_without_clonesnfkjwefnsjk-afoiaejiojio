//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int quantity;
    float price;
} Product;

typedef struct {
    Product products[MAX_SIZE];
    int num_products;
} Warehouse;

void init_warehouse(Warehouse* w) {
    w->num_products = 0;
}

void add_product(Warehouse* w, const char* name, int quantity, float price) {
    if (w->num_products >= MAX_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }

    Product p = {.name = name,.quantity = quantity,.price = price };
    strncpy(w->products[w->num_products].name, name, MAX_SIZE);
    w->products[w->num_products].quantity = quantity;
    w->products[w->num_products].price = price;
    w->num_products++;
}

void remove_product(Warehouse* w, int index) {
    if (index >= w->num_products || index < 0) {
        printf("Invalid product index.\n");
        return;
    }

    w->num_products--;
    for (int i = index; i < w->num_products; i++) {
        strncpy(w->products[i].name, w->products[i + 1].name, MAX_SIZE);
        w->products[i].quantity = w->products[i + 1].quantity;
        w->products[i].price = w->products[i + 1].price;
    }
}

void print_products(Warehouse* w) {
    printf("Product Name | Quantity | Price\n");
    for (int i = 0; i < w->num_products; i++) {
        printf("%-20s | %d | $%.2f\n", w->products[i].name, w->products[i].quantity, w->products[i].price);
    }
}

int main() {
    Warehouse w;
    init_warehouse(&w);

    add_product(&w, "Apples", 100, 1.00);
    add_product(&w, "Oranges", 50, 0.75);
    add_product(&w, "Bananas", 25, 0.50);

    print_products(&w);

    remove_product(&w, 1);

    print_products(&w);

    return 0;
}