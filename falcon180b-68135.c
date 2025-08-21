//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(char* name, int quantity) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    strcpy(products[num_products].name, name);
    products[num_products].quantity = quantity;
    num_products++;

    printf("Product added: %s (%d units)\n", name, quantity);
}

void remove_product(char* name) {
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            num_products--;
            printf("Product removed: %s\n", name);
            break;
        }
    }
}

void update_quantity(char* name, int quantity) {
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            printf("Quantity updated for %s: %d units\n", name, quantity);
            break;
        }
    }
}

void display_products() {
    printf("Product Inventory:\n");
    printf("--------------------\n");
    int i;
    for (i = 0; i < num_products; i++) {
        printf("%s (%d units)\n", products[i].name, products[i].quantity);
    }
}

int main() {
    add_product("Widget A", 100);
    add_product("Widget B", 200);
    add_product("Widget C", 50);

    display_products();

    update_quantity("Widget A", 75);

    remove_product("Widget B");

    display_products();

    return 0;
}