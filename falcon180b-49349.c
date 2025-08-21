//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} product_t;

product_t products[MAX_PRODUCTS];
int num_products = 0;

void add_product(char *name) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Too many products\n");
        return;
    }
    strcpy(products[num_products].name, name);
    products[num_products].quantity = 0;
    num_products++;
}

void remove_product(char *name) {
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            memmove(&products[i], &products[i+1], (num_products - i - 1) * sizeof(product_t));
            num_products--;
            return;
        }
    }
    printf("Error: Product not found\n");
}

void update_quantity(char *name, int new_quantity) {
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = new_quantity;
            return;
        }
    }
    printf("Error: Product not found\n");
}

void print_products() {
    int i;
    for (i = 0; i < num_products; i++) {
        printf("%s - %d\n", products[i].name, products[i].quantity);
    }
}

int main() {
    add_product("Widget");
    add_product("Gizmo");
    print_products();
    update_quantity("Widget", 42);
    print_products();
    remove_product("Gizmo");
    print_products();
    return 0;
}