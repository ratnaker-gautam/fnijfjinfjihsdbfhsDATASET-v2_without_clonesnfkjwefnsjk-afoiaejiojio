//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 101
#define MAX_PRODUCT_NAME_LENGTH 50

typedef struct Product {
    char name[MAX_PRODUCT_NAME_LENGTH + 1];
    int quantity;
} Product;

static Product products[TABLE_SIZE];
static int hash_func(const char *str) {
    int hash = 0;
    for (int i = 0; str[i]; i++) {
        hash += tolower(str[i]);
    }
    return hash % TABLE_SIZE;
}

void add_product(const char *name, int quantity) {
    int index = hash_func(name);
    for (int i = index; products[i].name; i = (i + 1) % TABLE_SIZE) {
        if (!strcmp(products[i].name, name)) {
            products[i].quantity += quantity;
            return;
        }
    }

    strcpy(products[index].name, name);
    products[index].quantity = quantity;
}

int get_product_quantity(const char *name) {
    int index = hash_func(name);
    for (int i = index; products[i].name; i = (i + 1) % TABLE_SIZE) {
        if (!strcmp(products[i].name, name)) {
            return products[i].quantity;
        }
    }

    return -1;
}

int main() {
    add_product("apple", 10);
    add_product("banana", 5);
    add_product("apple", 3);

    printf("Apple quantity: %d\n", get_product_quantity("apple"));
    printf("Banana quantity: %d\n", get_product_quantity("banana"));

    return 0;
}