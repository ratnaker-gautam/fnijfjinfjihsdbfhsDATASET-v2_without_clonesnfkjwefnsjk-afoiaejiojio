//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define MAX_PRODUCTS 100

typedef struct {
    char name[20];
    double price;
    int quantity;
} Product;

Product products[MAX_PRODUCTS];

int num_products = 0;

void add_product(const char *name, double price, int quantity) {
    Product new_product;
    strcpy(new_product.name, name);
    new_product.price = price;
    new_product.quantity = quantity;

    if (num_products < MAX_PRODUCTS) {
        products[num_products++] = new_product;
    } else {
        printf("Inventory is full.\n");
    }
}

void remove_product(const char *name) {
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            num_products--;
            for (int j = i; j < num_products; j++) {
                products[j] = products[j + 1];
            }
            break;
        }
    }
}

void update_price(const char *name, double new_price) {
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].price = new_price;
            break;
        }
    }
}

void update_quantity(const char *name, int new_quantity) {
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = new_quantity;
            break;
        }
    }
}

void display_inventory() {
    int i;
    printf("Inventory:\n");
    for (i = 0; i < num_products; i++) {
        printf("%s - $%.2f (%.2f%%)\n", products[i].name, products[i].price, ((double)products[i].quantity / 100.0) * 100.0);
    }
}

int main() {
    add_product("Apples", 1.50, 100);
    add_product("Bananas", 0.75, 50);
    add_product("Oranges", 0.99, 75);
    add_product("Grapes", 2.50, 25);

    display_inventory();

    remove_product("Apples");

    display_inventory();

    update_quantity("Bananas", 75);

    display_inventory();

    update_price("Oranges", 1.25);

    display_inventory();

    return 0;
}