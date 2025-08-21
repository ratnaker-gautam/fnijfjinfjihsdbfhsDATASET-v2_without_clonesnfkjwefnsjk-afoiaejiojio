//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: puzzling
#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

typedef struct product {
    char name[MAX_NAME_LENGTH];
    int quantity;
} product_t;

void add_product(product_t products[], int num_products, char* name, int quantity) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity += quantity;
            return;
        }
    }
    strcpy(products[num_products].name, name);
    products[num_products].quantity = quantity;
    num_products++;
}

void remove_product(product_t products[], int num_products, char* name) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            for (int j = i; j < num_products - 1; j++) {
                strcpy(products[j].name, products[j + 1].name);
                products[j].quantity = products[j + 1].quantity;
            }
            num_products--;
            return;
        }
    }
}

void display_products(product_t products[], int num_products) {
    for (int i = 0; i < num_products; i++) {
        printf("%s: %d\n", products[i].name, products[i].quantity);
    }
}

int main() {
    product_t products[MAX_PRODUCTS];
    int num_products = 0;

    add_product(products, num_products, "Apples", 50);
    add_product(products, num_products, "Oranges", 25);
    add_product(products, num_products, "Bananas", 75);

    display_products(products, num_products);

    remove_product(products, num_products, "Apples");

    display_products(products, num_products);

    return 0;
}