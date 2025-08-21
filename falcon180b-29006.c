//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCT_NAME_LENGTH 100
#define MAX_PRODUCT_QUANTITY 1000
#define MAX_PRODUCTS 100

typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
} product_t;

product_t products[MAX_PRODUCTS];

int num_products = 0;

void add_product(char* name, int quantity) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: cannot add more products.\n");
        return;
    }

    strcpy(products[num_products].name, name);
    products[num_products].quantity = quantity;
    num_products++;
}

void remove_product(char* name) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            num_products--;
            for (int j = i; j < num_products; j++) {
                strcpy(products[j].name, products[j + 1].name);
                products[j].quantity = products[j + 1].quantity;
            }
            break;
        }
    }
}

void update_product(char* name, int quantity) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            break;
        }
    }
}

void display_products() {
    printf("Product Inventory:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s: %d\n", products[i].name, products[i].quantity);
    }
}

int main() {
    add_product("Apple", 100);
    add_product("Banana", 50);
    add_product("Cherry", 25);

    display_products();

    update_product("Apple", 75);

    display_products();

    remove_product("Banana");

    display_products();

    return 0;
}