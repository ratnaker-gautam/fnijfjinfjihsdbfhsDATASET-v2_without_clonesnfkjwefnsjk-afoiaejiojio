//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_PRICE_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int price;
} Product;

typedef struct {
    Product products[MAX_PRODUCTS];
    int num_products;
} Inventory;

void add_product(Inventory* inv, const char* name, int price) {
    if (inv->num_products >= MAX_PRODUCTS) {
        fprintf(stderr, "Inventory is full\n");
        return;
    }

    strncpy(inv->products[inv->num_products].name, name, MAX_NAME_LENGTH);
    inv->products[inv->num_products].price = price;
    inv->num_products++;
}

void remove_product(Inventory* inv, const char* name) {
    int i;
    for (i = 0; i < inv->num_products; i++) {
        if (strcmp(inv->products[i].name, name) == 0) {
            for (int j = i; j < inv->num_products - 1; j++) {
                inv->products[j] = inv->products[j + 1];
            }
            inv->num_products--;
            return;
        }
    }

    fprintf(stderr, "Product not found\n");
}

void display_inventory(Inventory* inv) {
    int i;
    printf("Inventory:\n");
    for (i = 0; i < inv->num_products; i++) {
        printf("Product %d: %s - $%.2f\n", i + 1, inv->products[i].name, inv->products[i].price);
    }
}

int main() {
    Inventory inv;
    inv.num_products = 0;

    add_product(&inv, "Apple", 1.00);
    add_product(&inv, "Banana", 0.50);
    add_product(&inv, "Orange", 0.75);
    add_product(&inv, "Grape", 1.25);

    display_inventory(&inv);

    remove_product(&inv, "Orange");
    display_inventory(&inv);

    return 0;
}