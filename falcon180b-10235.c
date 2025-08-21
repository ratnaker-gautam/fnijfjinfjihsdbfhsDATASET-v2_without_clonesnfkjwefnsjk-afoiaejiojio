//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    double price;
} Product;

Product products[MAX_PRODUCTS];

int num_products = 0;

void add_product(char* name, int quantity, double price) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Cannot add more products.\n");
        return;
    }

    strcpy(products[num_products].name, name);
    products[num_products].quantity = quantity;
    products[num_products].price = price;

    num_products++;
}

void remove_product(int index) {
    if (index >= num_products || index < 0) {
        printf("Error: Invalid product index.\n");
        return;
    }

    num_products--;

    for (int i = index; i < num_products; i++) {
        strcpy(products[i].name, products[i+1].name);
        products[i].quantity = products[i+1].quantity;
        products[i].price = products[i+1].price;
    }
}

void display_products() {
    printf("Product Inventory:\n");
    printf("-----------------\n");

    for (int i = 0; i < num_products; i++) {
        printf("%d. %s - Quantity: %d - Price: $%.2f\n", i+1, products[i].name, products[i].quantity, products[i].price);
    }

    printf("\n");
}

int main() {
    add_product("Apple", 100, 0.50);
    add_product("Banana", 50, 0.25);
    add_product("Orange", 75, 0.75);

    display_products();

    remove_product(1);

    display_products();

    return 0;
}