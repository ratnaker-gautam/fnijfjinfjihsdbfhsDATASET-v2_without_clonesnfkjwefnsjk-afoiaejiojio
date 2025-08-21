//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 100

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
} Product;

Product inventory[MAX_PRODUCTS];

void add_product(const char *name, int quantity) {
    for (int i = 0; i < MAX_PRODUCTS; ++i) {
        if (inventory[i].quantity == 0) {
            strcpy(inventory[i].name, name);
            inventory[i].quantity = quantity;
            break;
        }
    }
}

void remove_product(const char *name) {
    for (int i = 0; i < MAX_PRODUCTS; ++i) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = 0;
            break;
        }
    }
}

void display_inventory() {
    printf("--- Romeo's Apothecary --- \n");
    printf("Product\t\tQuantity\n");
    printf("-----------------------\n");
    for (int i = 0; i < MAX_PRODUCTS; ++i) {
        if (inventory[i].quantity > 0) {
            printf("%s\t\t%d\n", inventory[i].name, inventory[i].quantity);
        }
    }
}

int main() {
    add_product("Rose", 14);
    add_product("Juliet's Balm", 7);
    add_product("Lavender Oil", 21);

    display_inventory();

    remove_product("Juliet's Balm");

    display_inventory();

    return 0;
}