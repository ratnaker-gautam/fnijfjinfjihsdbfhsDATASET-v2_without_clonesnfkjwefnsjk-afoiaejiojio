//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct product {
    char name[50];
    int quantity;
    float price;
} product;

product inventory[100];
int inventory_size = 0;

void add_product(char *name, int quantity, float price) {
    strcpy(inventory[inventory_size].name, name);
    inventory[inventory_size].quantity = quantity;
    inventory[inventory_size].price = price;
    inventory_size++;
}

void remove_product(char *name) {
    int i;
    for (i = 0; i < inventory_size; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i] = inventory[inventory_size - 1];
            inventory_size--;
            break;
        }
    }
}

void update_product(char *name, int quantity, float price) {
    int i;
    for (i = 0; i < inventory_size; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = quantity;
            inventory[i].price = price;
            break;
        }
    }
}

void print_inventory() {
    int i;
    for (i = 0; i < inventory_size; i++) {
        printf("%s %d %f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

void search_product(char *name) {
    int i;
    for (i = 0; i < inventory_size; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            printf("%s %d %f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
            break;
        }
    }
}

int main() {
    add_product("Apple", 100, 1.0);
    add_product("Orange", 50, 0.5);
    add_product("Banana", 25, 0.25);
    print_inventory();
    remove_product("Orange");
    print_inventory();
    update_product("Apple", 150, 1.2);
    print_inventory();
    search_product("Banana");
    return 0;
}