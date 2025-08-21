//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_SIZE 1000

typedef struct {
    char name[50];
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
    w->products[w->num_products++] = p;
    return 0;
}

int remove_product(Warehouse* w, char* name) {
    int i;
    for (i = 0; i < w->num_products; i++) {
        if (strcmp(w->products[i].name, name) == 0) {
            w->num_products--;
            return 0;
        }
    }
    printf("Product not found!\n");
    return -1;
}

int update_product(Warehouse* w, char* name, int quantity, float price) {
    int i;
    for (i = 0; i < w->num_products; i++) {
        if (strcmp(w->products[i].name, name) == 0) {
            w->products[i].quantity = quantity;
            w->products[i].price = price;
            return 0;
        }
    }
    printf("Product not found!\n");
    return -1;
}

void print_warehouse(Warehouse* w) {
    int i;
    for (i = 0; i < w->num_products; i++) {
        printf("%s %d $%.2f\n", w->products[i].name, w->products[i].quantity, w->products[i].price);
    }
}

int main() {
    Warehouse w;
    init_warehouse(&w);

    add_product(&w, (Product) {"Apple", 100, 0.50});
    add_product(&w, (Product) {"Banana", 200, 0.25});
    add_product(&w, (Product) {"Orange", 300, 0.75});

    print_warehouse(&w);

    remove_product(&w, "Banana");

    print_warehouse(&w);

    update_product(&w, "Apple", 150, 0.60);

    print_warehouse(&w);

    return 0;
}