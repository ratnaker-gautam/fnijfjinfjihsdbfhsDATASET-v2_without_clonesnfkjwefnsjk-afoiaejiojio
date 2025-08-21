//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define PRODUCT_NAME_LENGTH 50

typedef struct {
    char name[PRODUCT_NAME_LENGTH];
    int quantity;
} Product;

Product inventory[MAX_PRODUCTS];

void add_product(char *name, int quantity) {
    for (int i = 0; i < MAX_PRODUCTS; ++i) {
        if (inventory[i].quantity == 0) {
            strcpy(inventory[i].name, name);
            inventory[i].quantity = quantity;
            break;
        }
    }
}

void remove_product(char *name) {
    for (int i = 0; i < MAX_PRODUCTS; ++i) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = 0;
            break;
        }
    }
}

void print_inventory() {
    printf("Product Inventory:\n");
    for (int i = 0; i < MAX_PRODUCTS; ++i) {
        if (inventory[i].quantity > 0) {
            printf("%s: %d\n", inventory[i].name, inventory[i].quantity);
        }
    }
}

int main() {
    add_product("Apple", 20);
    add_product("Banana", 15);
    add_product("Orange", 12);

    print_inventory();

    remove_product("Banana");

    print_inventory();

    return 0;
}