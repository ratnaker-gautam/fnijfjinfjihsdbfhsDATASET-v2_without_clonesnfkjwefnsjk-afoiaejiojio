//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 999

typedef struct {
    char name[MAX_NAME_LEN];
    int stock;
} Product;

Product inventory[MAX_PRODUCTS];

void init_products() {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        inventory[i].stock = MAX_QUANTITY;
        strcpy(inventory[i].name, "");
    }
}

bool add_product(const char *name, int quantity) {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].name, "") == 0) {
            strcpy(inventory[i].name, name);
            inventory[i].stock -= quantity;
            return true;
        }
    }
    return false;
}

void print_inventory() {
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].name, "") != 0) {
            printf("%s: %d\n", inventory[i].name, inventory[i].stock);
        }
    }
}

int main() {
    init_products();

    const char *product_names[] = {
        "Widget",
        "Gizmo",
        "Thingamajig"
    };

    int quantities[] = {3, 5, 7};

    for (int i = 0; i < 3; i++) {
        bool success = add_product(product_names[i], quantities[i]);
        if (!success) {
            printf("Failed to add product: %s\n", product_names[i]);
        }
    }

    print_inventory();

    return 0;
}