//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 1000

typedef struct product {
    char name[MAX_NAME_LEN];
    int quantity;
} Product;

void add_product(Product* products, int num_products, char* name, int quantity) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity += quantity;
            return;
        }
    }
    strncpy(products[num_products].name, name, MAX_NAME_LEN);
    products[num_products].quantity = quantity;
    num_products++;
}

void remove_product(Product* products, int num_products, char* name) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            for (int j = i; j < num_products - 1; j++) {
                products[j] = products[j + 1];
            }
            num_products--;
            return;
        }
    }
}

void display_products(Product* products, int num_products) {
    printf("Products:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s: %d\n", products[i].name, products[i].quantity);
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int num_products = 0;

    add_product(products, num_products, "Apples", 100);
    add_product(products, num_products, "Oranges", 200);
    display_products(products, num_products);

    remove_product(products, num_products, "Apples");
    display_products(products, num_products);

    return 0;
}