//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 1000

struct product {
    char name[MAX_NAME_LEN];
    int quantity;
};

void add_product(struct product* products, int num_products, char* name, int quantity) {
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

void remove_product(struct product* products, int* num_products, char* name) {
    for (int i = 0; i < *num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            *num_products -= 1;
            for (int j = i; j < *num_products; j++) {
                strcpy(products[j].name, products[j+1].name);
                products[j].quantity = products[j+1].quantity;
            }
            break;
        }
    }
}

void print_products(struct product* products, int num_products) {
    for (int i = 0; i < num_products; i++) {
        printf("%s: %d\n", products[i].name, products[i].quantity);
    }
}

int main() {
    struct product products[MAX_PRODUCTS];
    int num_products = 0;

    add_product(products, num_products, "Apples", 10);
    add_product(products, num_products, "Oranges", 5);
    add_product(products, num_products, "Bananas", 15);

    print_products(products, num_products);

    remove_product(products, &num_products, "Apples");

    print_products(products, num_products);

    return 0;
}