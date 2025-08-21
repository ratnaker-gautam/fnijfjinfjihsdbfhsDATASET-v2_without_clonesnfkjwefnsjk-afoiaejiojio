//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_QUANTITY 999

typedef struct {
    char name[MAX_NAME_LEN];
    int stock;
} Product;

void initialize_inventory(Product inventory[MAX_PRODUCTS]);
void add_product(Product inventory[], const char *name, int quantity);
void remove_product(Product inventory[], const char *name);
void print_inventory(const Product inventory[MAX_PRODUCTS]);

int main() {
    Product inventory[MAX_PRODUCTS];
    initialize_inventory(inventory);

    add_product(inventory, "Apple", 10);
    add_product(inventory, "Banana", 20);
    add_product(inventory, "Orange", 30);

    print_inventory(inventory);

    remove_product(inventory, "Banana");
    print_inventory(inventory);

    return 0;
}

void initialize_inventory(Product inventory[MAX_PRODUCTS]) {
    for (size_t i = 0; i < MAX_PRODUCTS; i++) {
        strcpy(inventory[i].name, "");
        inventory[i].stock = 0;
    }
}

void add_product(Product inventory[], const char *name, int quantity) {
    for (size_t i = 0; i < MAX_PRODUCTS; i++) {
        if (strlen(inventory[i].name) == 0) {
            strcpy(inventory[i].name, name);
            inventory[i].stock = quantity;
            break;
        }
    }
}

void remove_product(Product inventory[], const char *name) {
    for (size_t i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].stock = 0;
            strcpy(inventory[i].name, "");
            break;
        }
    }
}

void print_inventory(const Product inventory[MAX_PRODUCTS]) {
    printf("\nCurrent Inventory:\n");

    for (size_t i = 0; i < MAX_PRODUCTS; i++) {
        if (strlen(inventory[i].name) > 0 && inventory[i].stock > 0) {
            printf("%-20s : %d\n", inventory[i].name, inventory[i].stock);
        }
    }
}