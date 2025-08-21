//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

typedef struct {
    char name[50];
    int stock;
    float price;
} Product;

Product inventory[MAX_PRODUCTS];
int num_products = 0;

void add_product(char *name, int stock, float price) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Inventory is full.\n");
        return;
    }

    strcpy(inventory[num_products].name, name);
    inventory[num_products].stock = stock;
    inventory[num_products].price = price;

    num_products++;
}

void remove_product(char *name) {
    int i;

    for (i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            for (int j = i; j < num_products - 1; j++) {
                inventory[j] = inventory[j + 1];
            }
            num_products--;
            break;
        }
    }
}

void display_inventory() {
    int i;

    printf("\nCurrent Inventory:\n");
    for (i = 0; i < num_products; i++) {
        printf("%s\tStock: %d\tPrice: %.2f\n", inventory[i].name, inventory[i].stock, inventory[i].price);
    }
}

void search_product(char *name) {
    int i;

    for (i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            printf("\nProduct found:\n");
            printf("%s\tStock: %d\tPrice: %.2f\n", inventory[i].name, inventory[i].stock, inventory[i].price);
            return;
        }
    }

    printf("Product not found.\n");
}

int main() {
    add_product("Apple", 10, 0.5);
    add_product("Banana", 20, 0.3);
    add_product("Orange", 15, 0.6);

    display_inventory();

    search_product("Banana");

    remove_product("Apple");

    display_inventory();

    return 0;
}