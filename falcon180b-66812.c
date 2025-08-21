//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: cheerful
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

void add_product(struct product *products, int num_products, char *name) {
    int i;

    for (i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity += 1;
            return;
        }
    }

    printf("Product not found. Adding %s with quantity 1.\n", name);
    strcpy(products[num_products].name, name);
    products[num_products].quantity = 1;
    num_products += 1;
}

void remove_product(struct product *products, int num_products, char *name) {
    int i;

    for (i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity -= 1;
            if (products[i].quantity == 0) {
                memmove(&products[i], &products[i+1], (num_products - i - 1) * sizeof(struct product));
                num_products -= 1;
            }
            return;
        }
    }

    printf("Product not found.\n");
}

void display_products(struct product *products, int num_products) {
    int i;

    for (i = 0; i < num_products; i++) {
        printf("%s: %d\n", products[i].name, products[i].quantity);
    }
}

int main() {
    struct product products[MAX_PRODUCTS];
    int num_products = 0;

    add_product(products, num_products, "Apples");
    add_product(products, num_products, "Oranges");
    add_product(products, num_products, "Bananas");

    display_products(products, num_products);

    remove_product(products, num_products, "Apples");

    display_products(products, num_products);

    return 0;
}