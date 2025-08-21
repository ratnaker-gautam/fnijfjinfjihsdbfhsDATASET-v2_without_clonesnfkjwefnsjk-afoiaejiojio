//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define PRODUCT_NAME_LENGTH 50

typedef struct {
    char name[PRODUCT_NAME_LENGTH];
    int stock;
} Product;

Product inventory[MAX_PRODUCTS];

int find_product(char *name) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_product(char *name, int stock) {
    int index = find_product(name);
    if (index != -1) {
        inventory[index].stock += stock;
    } else {
        strcpy(inventory[MAX_PRODUCTS - 1].name, name);
        inventory[MAX_PRODUCTS - 1].stock = stock;
    }
}

void remove_product(char *name, int quantity) {
    int index = find_product(name);
    if (index != -1) {
        inventory[index].stock -= quantity;
    }
}

void print_inventory() {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (inventory[i].stock > 0) {
            printf("%s: %d\n", inventory[i].name, inventory[i].stock);
        }
    }
}

int main() {
    add_product("Apple", 10);
    add_product("Banana", 5);
    add_product("Apple", 3);
    remove_product("Apple", 2);
    print_inventory();

    return 0;
}