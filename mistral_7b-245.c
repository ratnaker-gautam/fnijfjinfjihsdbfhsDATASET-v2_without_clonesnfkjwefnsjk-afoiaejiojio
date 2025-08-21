//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 50
#define PRODUCT_NAME_LENGTH 50

typedef struct {
    char name[PRODUCT_NAME_LENGTH];
    int quantity;
} Product;

Product inventory[MAX_PRODUCTS];
int current_product_count = 0;

void add_product(const char* product_name, int initial_quantity) {
    if (current_product_count >= MAX_PRODUCTS) {
        printf("Inventory is full!\n");
        return;
    }
    strcpy(inventory[current_product_count].name, product_name);
    inventory[current_product_count].quantity = initial_quantity;
    current_product_count++;
}

void remove_product(const char* product_name) {
    int index = -1;
    for (int i = 0; i < current_product_count; i++) {
        if (strcmp(inventory[i].name, product_name) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Product not found!\n");
        return;
    }
    for (int j = index; j < current_product_count - 1; j++) {
        inventory[j] = inventory[j + 1];
    }
    current_product_count--;
}

void display_inventory() {
    if (current_product_count == 0) {
        printf("Inventory is empty!\n");
        return;
    }
    printf("Current Inventory:\n");
    for (int i = 0; i < current_product_count; i++) {
        printf("%s: %d\n", inventory[i].name, inventory[i].quantity);
    }
}

void search_product(const char* product_name) {
    int index = -1;
    for (int i = 0; i < current_product_count; i++) {
        if (strcmp(inventory[i].name, product_name) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Product not found!\n");
        return;
    }
    printf("Product %s found with quantity %d.\n", product_name, inventory[index].quantity);
}

int main() {
    add_product("Apple", 10);
    add_product("Banana", 5);
    add_product("Orange", 7);
    add_product("Mango", 3);

    display_inventory();

    search_product("Orange");

    remove_product("Banana");

    display_inventory();

    search_product("Banana");

    return 0;
}