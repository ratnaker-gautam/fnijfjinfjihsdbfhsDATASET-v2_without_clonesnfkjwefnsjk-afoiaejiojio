//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

typedef struct {
    char name[50];
    int quantity;
    float price;
} product;

product inventory[MAX_PRODUCTS];
int num_products = 0;

void add_product(char *name, int quantity, float price) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Inventory is full!\n");
        return;
    }

    strcpy(inventory[num_products].name, name);
    inventory[num_products].quantity = quantity;
    inventory[num_products].price = price;
    num_products++;
}

void remove_product(char *name) {
    int i;

    for (i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i] = inventory[num_products - 1];
            num_products--;
            return;
        }
    }

    printf("Product not found!\n");
}

void update_product(char *name, int quantity, float price) {
    int i;

    for (i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = quantity;
            inventory[i].price = price;
            return;
        }
    }

    printf("Product not found!\n");
}

void print_inventory() {
    int i;

    printf("Inventory:\n");
    for (i = 0; i < num_products; i++) {
        printf("%s %d %f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

int main() {
    add_product("Apple", 10, 1.0);
    add_product("Orange", 20, 1.5);
    add_product("Banana", 30, 2.0);

    print_inventory();

    remove_product("Orange");

    print_inventory();

    update_product("Apple", 50, 0.5);

    print_inventory();

    return 0;
}