//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: light-weight
#include <stdio.h>
#include <string.h>
#define MAX_PRODUCTS 50

typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

Product inventory[MAX_PRODUCTS];
int num_products = 0;

void add_product(const char *name, int quantity, float price) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Inventory is full.\n");
        return;
    }
    strcpy(inventory[num_products].name, name);
    inventory[num_products].quantity = quantity;
    inventory[num_products].price = price;
    num_products++;
}

void remove_product(const char *name) {
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            num_products--;
            for (int j = i; j < num_products; j++) {
                inventory[j] = inventory[j + 1];
            }
            break;
        }
    }
}

void display_inventory() {
    int i;
    printf("Product Inventory:\n");
    printf("--------------------\n");
    for (i = 0; i < num_products; i++) {
        printf("%s\t%d\t%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

int main() {
    add_product("Apple", 10, 1.5);
    add_product("Banana", 20, 0.8);
    add_product("Orange", 5, 1.2);

    display_inventory();

    remove_product("Banana");

    display_inventory();

    add_product("Mango", 15, 1.0);

    display_inventory();

    return 0;
}