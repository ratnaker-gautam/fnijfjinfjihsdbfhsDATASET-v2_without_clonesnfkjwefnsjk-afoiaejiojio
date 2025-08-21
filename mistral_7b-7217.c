//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PRODUCTS 50
#define PRODUCT_NAME_SIZE 50
#define PRODUCT_QUANTITY_SIZE 10
#define PRODUCT_EXPIRATION_DATE_SIZE 11

typedef struct {
    char name[PRODUCT_NAME_SIZE];
    int quantity;
    char expiration_date[PRODUCT_EXPIRATION_DATE_SIZE];
} Product;

Product inventory[MAX_PRODUCTS];
int num_products = 0;

void add_product(char *name, int quantity, char *expiration_date) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Inventory is full!\n");
        return;
    }

    strcpy(inventory[num_products].name, name);
    inventory[num_products].quantity = quantity;
    strcpy(inventory[num_products].expiration_date, expiration_date);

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
            return;
        }
    }

    printf("Product not found!\n");
}

void list_inventory() {
    int i;

    printf("\nCurrent inventory:\n");

    for (i = 0; i < num_products; i++) {
        printf("%s (Quantity: %d, Expiration Date: %s)\n", inventory[i].name, inventory[i].quantity, inventory[i].expiration_date);
    }
}

int main() {
    srand(time(NULL));

    add_product("Canned Food", 15, "2023-12-31");
    add_product("Water Bottles", 20, "2025-01-01");
    add_product("Medicine", 8, "2022-11-30");

    list_inventory();

    add_product("Bullets", 50, "N/A");

    list_inventory();

    remove_product("Canned Food");

    list_inventory();

    return 0;
}