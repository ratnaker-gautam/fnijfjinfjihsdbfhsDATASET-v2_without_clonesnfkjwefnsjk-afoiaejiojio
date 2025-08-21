//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50

struct product {
    char name[MAX_NAME_LEN];
    int quantity;
    float price;
};

void add_product(struct product *products, int num_products, char *name, int qty, float price) {
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity += qty;
            return;
        }
    }
    strcpy(products[num_products].name, name);
    products[num_products].quantity = qty;
    products[num_products].price = price;
    num_products++;
}

void display_products(struct product *products, int num_products) {
    int i;
    for (i = 0; i < num_products; i++) {
        printf("%s - %d units - $%.2f\n", products[i].name, products[i].quantity, products[i].price);
    }
}

void remove_product(struct product *products, int *num_products, char *name) {
    int i;
    for (i = 0; i < *num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            memmove(&products[i], &products[i+1], (*num_products - i - 1) * sizeof(struct product));
            (*num_products)--;
            return;
        }
    }
}

int main() {
    struct product products[MAX_PRODUCTS];
    int num_products = 0;

    add_product(products, num_products, "Widget", 100, 5.99);
    add_product(products, num_products, "Gizmo", 50, 9.99);

    display_products(products, num_products);

    remove_product(products, &num_products, "Widget");

    display_products(products, num_products);

    return 0;
}