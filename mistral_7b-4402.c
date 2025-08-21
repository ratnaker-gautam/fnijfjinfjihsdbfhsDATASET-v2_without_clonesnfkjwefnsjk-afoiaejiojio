//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define PRODUCT_NAME_LENGTH 50
#define PRODUCT_QUANTITY_LENGTH 10

typedef struct Product {
    char name[PRODUCT_NAME_LENGTH];
    int quantity;
} Product;

typedef struct Inventory {
    Product products[MAX_PRODUCTS];
    int current_product;
} Inventory;

void initialize_inventory(Inventory *inventory) {
    inventory->current_product = 0;
}

void add_product(Inventory *inventory, const char *product_name, int quantity) {
    if (inventory->current_product >= MAX_PRODUCTS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    strcpy(inventory->products[inventory->current_product].name, product_name);
    inventory->products[inventory->current_product].quantity = quantity;
    inventory->current_product++;
}

void display_inventory(const Inventory *inventory) {
    printf("Current Inventory:\n");
    for (int i = 0; i < inventory->current_product; i++) {
        printf("%s: %d\n", inventory->products[i].name, inventory->products[i].quantity);
    }
}

int main() {
    Inventory inventory;
    initialize_inventory(&inventory);

    add_product(&inventory, "Apple", 20);
    add_product(&inventory, "Banana", 15);
    add_product(&inventory, "Orange", 30);

    display_inventory(&inventory);

    return 0;
}