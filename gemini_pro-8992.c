//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[256];
    int quantity;
    float price;
} product;

product *inventory;
int num_products;

void add_product(char *name, int quantity, float price) {
    inventory = realloc(inventory, (num_products + 1) * sizeof(product));
    strcpy(inventory[num_products].name, name);
    inventory[num_products].quantity = quantity;
    inventory[num_products].price = price;
    num_products++;
}

void remove_product(char *name) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            for (int j = i; j < num_products - 1; j++) {
                inventory[j] = inventory[j + 1];
            }
            num_products--;
            break;
        }
    }
}

void update_product(char *name, int quantity, float price) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = quantity;
            inventory[i].price = price;
            break;
        }
    }
}

void print_inventory() {
    printf("Inventory:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s: %d units, $%.2f each\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

int main() {
    inventory = malloc(0);
    num_products = 0;

    add_product("Apples", 10, 1.50);
    add_product("Bananas", 15, 2.00);
    add_product("Oranges", 20, 2.50);

    print_inventory();

    remove_product("Bananas");

    print_inventory();

    update_product("Apples", 15, 1.75);

    print_inventory();

    free(inventory);

    return 0;
}