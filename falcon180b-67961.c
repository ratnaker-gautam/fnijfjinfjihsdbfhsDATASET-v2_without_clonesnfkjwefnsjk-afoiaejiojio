//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_PRODUCT_NAME_LENGTH 50

typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(char* name, int quantity) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: cannot add more products\n");
        return;
    }

    strcpy(products[num_products].name, name);
    products[num_products].quantity = quantity;
    num_products++;
}

void remove_product(int index) {
    if (index < 0 || index >= num_products) {
        printf("Error: invalid product index\n");
        return;
    }

    num_products--;
    for (int i = index; i < num_products; i++) {
        strcpy(products[i].name, products[i+1].name);
        products[i].quantity = products[i+1].quantity;
    }
}

void update_product_quantity(int index, int quantity) {
    if (index < 0 || index >= num_products) {
        printf("Error: invalid product index\n");
        return;
    }

    products[index].quantity = quantity;
}

void print_products() {
    printf("Products:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s: %d\n", products[i].name, products[i].quantity);
    }
}

int main() {
    add_product("Apples", 100);
    add_product("Oranges", 200);
    add_product("Bananas", 300);

    print_products();

    remove_product(1);

    print_products();

    update_product_quantity(0, 500);

    print_products();

    return 0;
}