//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: Ada Lovelace
/*
 * Ada Lovelace's Product Inventory System
 * An elegant and poetic C program to manage a product inventory.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int stock;
} Product;

#define MAX_PRODUCTS 100

Product inventory[MAX_PRODUCTS];
int num_products = 0;

/*
 * A function to add a new product to the inventory.
 */
void add_product(const char* product_name, int initial_stock) {
    if (num_products < MAX_PRODUCTS) {
        strcpy(inventory[num_products].name, product_name);
        inventory[num_products].stock = initial_stock;
        num_products++;
    } else {
        printf("Inventory is full.\n");
    }
}

/*
 * A function to display the current inventory.
 */
void display_inventory() {
    printf("\nCurrent Inventory:\n");

    for (int i = 0; i < num_products; i++) {
        printf("%s: %d units\n", inventory[i].name, inventory[i].stock);
    }
}

int main() {
    /*
     * A gentle beginning, a tender bloom of an idea.
     */
    add_product("Rose-scented soap", 20);
    add_product("Lavender sachets", 15);
    add_product("Jasmine tea", 30);

    /*
     * A gentle dance of creation, the inventory grows.
     */
    add_product("Mint tea", 25);
    add_product("Gardenia perfume", 12);

    /*
     * Display the current inventory, a sight to behold.
     */
    display_inventory();

    return 0;
}