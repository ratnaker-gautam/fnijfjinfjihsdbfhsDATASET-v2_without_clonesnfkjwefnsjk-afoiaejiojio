//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 20
#define MAX_PRICE 1000

struct product {
    char name[MAX_NAME_LENGTH];
    int price;
    int quantity;
};

void add_product(struct product *products, int *num_products, char *name, int price) {
    if (*num_products >= MAX_PRODUCTS) {
        printf("Warehouse is full. Cannot add more products.\n");
        return;
    }

    strcpy(products[*num_products].name, name);
    products[*num_products].price = price;
    products[*num_products].quantity = 0;

    (*num_products)++;
}

void update_quantity(struct product *products, int num_products, char *name, int quantity) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity += quantity;
            break;
        }
    }
}

void print_products(struct product *products, int num_products) {
    printf("Warehouse inventory:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s: %d\n", products[i].name, products[i].quantity);
    }
}

int main() {
    struct product products[MAX_PRODUCTS];
    int num_products = 0;

    add_product(products, &num_products, "Apple", 10);
    add_product(products, &num_products, "Orange", 20);
    add_product(products, &num_products, "Banana", 30);
    update_quantity(products, num_products, "Apple", 5);
    print_products(products, num_products);

    return 0;
}