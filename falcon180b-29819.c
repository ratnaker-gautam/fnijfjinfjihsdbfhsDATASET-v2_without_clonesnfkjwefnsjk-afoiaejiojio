//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_SIZE 50
#define MAX_QUANTITY 1000

struct product {
    char name[MAX_NAME_SIZE];
    int quantity;
    double price;
};

void add_product(struct product *products, int count, char *name, int quantity, double price) {
    if (count >= MAX_PRODUCTS) {
        printf("Error: Too many products.\n");
        return;
    }

    strcpy(products[count].name, name);
    products[count].quantity = quantity;
    products[count].price = price;

    count++;
}

void display_products(struct product *products, int count) {
    printf("Product List:\n");
    for (int i = 0; i < count; i++) {
        printf("%s - %d units - $%.2f\n", products[i].name, products[i].quantity, products[i].price);
    }
}

void update_quantity(struct product *products, int count, char *name, int quantity) {
    for (int i = 0; i < count; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity += quantity;
            printf("Quantity of '%s' updated.\n", name);
            return;
        }
    }

    printf("Product not found.\n");
}

void main() {
    struct product products[MAX_PRODUCTS];
    int count = 0;

    add_product(products, count, "Apples", 100, 0.99);
    add_product(products, count, "Bananas", 50, 0.49);
    add_product(products, count, "Oranges", 25, 0.89);

    display_products(products, count);

    update_quantity(products, count, "Apples", 25);

    display_products(products, count);
}