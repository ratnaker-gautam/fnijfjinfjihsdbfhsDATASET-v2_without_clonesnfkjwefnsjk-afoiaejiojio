//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct product {
    char name[50];
    int quantity;
    float price;
};

struct warehouse {
    struct product products[100];
    int num_products;
};

void add_product(struct warehouse *warehouse, struct product product) {
    warehouse->products[warehouse->num_products] = product;
    warehouse->num_products++;
}

void remove_product(struct warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i] = warehouse->products[warehouse->num_products - 1];
            warehouse->num_products--;
            break;
        }
    }
}

void print_warehouse(struct warehouse warehouse) {
    int i;
    for (i = 0; i < warehouse.num_products; i++) {
        printf("%s %d %.2f\n", warehouse.products[i].name, warehouse.products[i].quantity, warehouse.products[i].price);
    }
}

int main() {
    struct warehouse warehouse;
    warehouse.num_products = 0;

    struct product product1;
    strcpy(product1.name, "Apple");
    product1.quantity = 100;
    product1.price = 1.00;

    add_product(&warehouse, product1);

    struct product product2;
    strcpy(product2.name, "Orange");
    product2.quantity = 200;
    product2.price = 1.50;

    add_product(&warehouse, product2);

    print_warehouse(warehouse);

    remove_product(&warehouse, "Apple");

    print_warehouse(warehouse);

    return 0;
}