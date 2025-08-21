//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LEN 50
#define MAX_DESC_LEN 200

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    char description[MAX_DESC_LEN];
    int quantity;
    double price;
} product;

product inventory[MAX_PRODUCTS];
int num_products = 0;

void add_product(product *p) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    inventory[num_products++] = *p;
}

void remove_product(int id) {
    int i;

    for (i = 0; i < num_products; i++) {
        if (inventory[i].id == id) {
            inventory[i] = inventory[num_products - 1];
            num_products--;
            return;
        }
    }

    printf("Error: Product not found.\n");
}

void update_product(int id, product *p) {
    int i;

    for (i = 0; i < num_products; i++) {
        if (inventory[i].id == id) {
            inventory[i] = *p;
            return;
        }
    }

    printf("Error: Product not found.\n");
}

void print_inventory() {
    int i;

    printf("Inventory:\n");
    for (i = 0; i < num_products; i++) {
        printf("%d: %s - %s - %d - %f\n",
            inventory[i].id,
            inventory[i].name,
            inventory[i].description,
            inventory[i].quantity,
            inventory[i].price);
    }
}

int main() {
    product p1 = {1, "Product 1", "This is product 1.", 10, 10.0};
    product p2 = {2, "Product 2", "This is product 2.", 20, 20.0};
    product p3 = {3, "Product 3", "This is product 3.", 30, 30.0};

    add_product(&p1);
    add_product(&p2);
    add_product(&p3);

    print_inventory();

    remove_product(2);

    print_inventory();

    p1.price = 15.0;
    update_product(1, &p1);

    print_inventory();

    return 0;
}