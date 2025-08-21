//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct product {
    int id;
    char name[50];
    int quantity;
    float price;
};

struct warehouse {
    struct product products[100];
    int num_products;
};

void add_product(struct warehouse *warehouse, struct product product) {
    warehouse->products[warehouse->num_products++] = product;
}

void remove_product(struct warehouse *warehouse, int id) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (warehouse->products[i].id == id) {
            for (; i < warehouse->num_products - 1; i++) {
                warehouse->products[i] = warehouse->products[i + 1];
            }
            warehouse->num_products--;
            break;
        }
    }
}

void update_product(struct warehouse *warehouse, struct product product) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (warehouse->products[i].id == product.id) {
            warehouse->products[i] = product;
            break;
        }
    }
}

void print_warehouse(struct warehouse *warehouse) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        printf("Product ID: %d\n", warehouse->products[i].id);
        printf("Product Name: %s\n", warehouse->products[i].name);
        printf("Product Quantity: %d\n", warehouse->products[i].quantity);
        printf("Product Price: %f\n\n", warehouse->products[i].price);
    }
}

int main() {
    struct warehouse warehouse;
    warehouse.num_products = 0;

    struct product product1 = {1, "Product 1", 10, 10.0};
    struct product product2 = {2, "Product 2", 20, 20.0};
    struct product product3 = {3, "Product 3", 30, 30.0};

    add_product(&warehouse, product1);
    add_product(&warehouse, product2);
    add_product(&warehouse, product3);

    print_warehouse(&warehouse);

    remove_product(&warehouse, 2);

    print_warehouse(&warehouse);

    struct product product4 = {2, "Product 2", 40, 40.0};

    update_product(&warehouse, product4);

    print_warehouse(&warehouse);

    return 0;
}