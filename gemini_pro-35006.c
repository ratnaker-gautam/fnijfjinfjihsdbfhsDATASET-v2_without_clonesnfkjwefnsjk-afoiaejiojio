//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

typedef struct {
    int id;
    char name[51];
    int quantity;
    float price;
} product;

product inventory[MAX_PRODUCTS];
int num_products = 0;

void add_product(int id, char *name, int quantity, float price) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    product *p = &inventory[num_products++];
    p->id = id;
    strcpy(p->name, name);
    p->quantity = quantity;
    p->price = price;
}

void remove_product(int id) {
    int i;

    for (i = 0; i < num_products; i++) {
        if (inventory[i].id == id) {
            break;
        }
    }

    if (i >= num_products) {
        printf("Error: Product not found.\n");
        return;
    }

    for (; i < num_products - 1; i++) {
        inventory[i] = inventory[i + 1];
    }

    num_products--;
}

void update_product(int id, char *name, int quantity, float price) {
    int i;

    for (i = 0; i < num_products; i++) {
        if (inventory[i].id == id) {
            break;
        }
    }

    if (i >= num_products) {
        printf("Error: Product not found.\n");
        return;
    }

    product *p = &inventory[i];
    strcpy(p->name, name);
    p->quantity = quantity;
    p->price = price;
}

void print_inventory() {
    int i;

    for (i = 0; i < num_products; i++) {
        product *p = &inventory[i];
        printf("Product ID: %d, Name: %s, Quantity: %d, Price: %f\n", p->id, p->name, p->quantity, p->price);
    }
}

int main() {
    add_product(1, "Apple", 10, 1.00);
    add_product(2, "Banana", 20, 1.50);
    add_product(3, "Orange", 30, 2.00);

    print_inventory();

    remove_product(2);

    print_inventory();

    update_product(1, "Apple", 20, 1.20);

    print_inventory();

    return 0;
}