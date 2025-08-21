//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_CODE_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char code[MAX_CODE_LENGTH];
    int quantity;
} Product;

Product inventory[MAX_PRODUCTS];
int num_products = 0;

void add_product(char *name, char *code, int quantity) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Inventory is full.\n");
        return;
    }

    strcpy(inventory[num_products].name, name);
    strcpy(inventory[num_products].code, code);
    inventory[num_products].quantity = quantity;

    num_products++;
}

void search_product(char *code) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].code, code) == 0) {
            printf("Product: %s, Code: %s, Quantity: %d\n", inventory[i].name, inventory[i].code, inventory[i].quantity);
            return;
        }
    }

    printf("Product not found.\n");
}

void print_inventory() {
    for (int i = 0; i < num_products; i++) {
        printf("Product: %s, Code: %s, Quantity: %d\n", inventory[i].name, inventory[i].code, inventory[i].quantity);
    }
}

int main() {
    add_product("Silver Spoon", "SS001", 10);
    add_product("Monogrammed Pipe", "MP002", 5);
    add_product("Moroccan Slippers", "MS003", 3);

    print_inventory();

    search_product("MS003");

    return 0;
}