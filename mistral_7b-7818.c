//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define PRODUCT_NAME_LENGTH 50

typedef struct {
    char name[PRODUCT_NAME_LENGTH];
    int stock;
    float price;
} Product;

Product inventory[MAX_PRODUCTS];
int num_products = 0;

void add_product(const char *name, int stock, float price) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }
    strcpy(inventory[num_products].name, name);
    inventory[num_products].stock = stock;
    inventory[num_products].price = price;
    num_products++;
}

void display_inventory() {
    printf("\nCurrent Inventory:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s: %d units, $%.2f per unit\n", inventory[i].name, inventory[i].stock, inventory[i].price);
    }
}

void sell_product(const char *name, int quantity) {
    int product_index = -1;

    for (int i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            product_index = i;
            break;
        }
    }

    if (product_index == -1) {
        printf("Error: Product not found in inventory.\n");
        return;
    }

    if (quantity > inventory[product_index].stock) {
        printf("Error: Insufficient stock for the requested quantity.\n");
        return;
    }

    inventory[product_index].stock -= quantity;
    printf("%d unit(s) of %s sold.\n", quantity, name);
}

int main() {
    add_product("Laptop", 10, 899.99);
    add_product("Mouse", 20, 9.99);
    add_product("Keyboard", 15, 29.99);

    display_inventory();

    sell_product("Laptop", 5);
    sell_product("Mouse", 7);

    display_inventory();

    return 0;
}