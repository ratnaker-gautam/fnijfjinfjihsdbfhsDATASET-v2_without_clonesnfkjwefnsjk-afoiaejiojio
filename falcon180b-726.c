//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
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
        printf("Error: maximum number of products reached.\n");
        return;
    }

    strcpy(products[num_products].name, name);
    products[num_products].quantity = quantity;
    num_products++;
}

void update_quantity(int index, int quantity) {
    if (index < 0 || index >= num_products) {
        printf("Error: invalid product index.\n");
        return;
    }

    products[index].quantity = quantity;
}

void remove_product(int index) {
    if (index < 0 || index >= num_products) {
        printf("Error: invalid product index.\n");
        return;
    }

    for (int i = index; i < num_products - 1; i++) {
        strcpy(products[i].name, products[i+1].name);
        products[i].quantity = products[i+1].quantity;
    }

    num_products--;
}

void display_products() {
    printf("Product Inventory:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s - %d units\n", products[i].name, products[i].quantity);
    }
}

int main() {
    add_product("Apple", 50);
    add_product("Banana", 25);
    add_product("Orange", 75);

    display_products();

    update_quantity(1, 100);

    display_products();

    remove_product(2);

    display_products();

    return 0;
}