//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(char* name, int quantity) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached\n");
        return;
    }

    strcpy(products[num_products].name, name);
    products[num_products].quantity = quantity;
    num_products++;
}

void remove_product(char* name) {
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            memmove(&products[i], &products[i+1], (num_products - i - 1) * sizeof(Product));
            num_products--;
            return;
        }
    }
    printf("Error: Product not found\n");
}

void update_quantity(char* name, int quantity) {
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            return;
        }
    }
    printf("Error: Product not found\n");
}

void display_products() {
    if (num_products == 0) {
        printf("No products found\n");
        return;
    }

    printf("Product Name\tQuantity\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s\t\t%d\n", products[i].name, products[i].quantity);
    }
}

int main() {
    add_product("Apple", 10);
    add_product("Banana", 20);
    add_product("Orange", 30);

    display_products();

    remove_product("Banana");

    display_products();

    update_quantity("Apple", 15);

    display_products();

    return 0;
}