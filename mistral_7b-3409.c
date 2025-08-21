//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Product {
    int id;
    char name[50];
    int quantity;
} Product;

#define MAX_PRODUCTS 100

Product inventory[MAX_PRODUCTS];
int num_products = 0;

void add_product(int id, const char *name, int quantity) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Inventory is full.\n");
        return;
    }
    inventory[num_products].id = id;
    strcpy(inventory[num_products].name, name);
    inventory[num_products].quantity = quantity;
    num_products++;
}

void delete_product(int id) {
    for (int i = 0; i < num_products; i++) {
        if (inventory[i].id == id) {
            for (int j = i; j < num_products - 1; j++) {
                inventory[j] = inventory[j + 1];
            }
            num_products--;
            return;
        }
    }
    printf("Product not found.\n");
}

void display_inventory() {
    printf("ID\tName\tQuantity\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d\t%s\t%d\n", inventory[i].id, inventory[i].name, inventory[i].quantity);
    }
}

int main() {
    add_product(1, "Apple", 10);
    add_product(2, "Banana", 20);
    add_product(3, "Orange", 15);
    display_inventory();
    delete_product(2);
    display_inventory();
    delete_product(1);
    display_inventory();
    add_product(4, "Grapes", 5);
    display_inventory();
    return 0;
}