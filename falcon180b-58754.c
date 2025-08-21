//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

struct product {
    char name[MAX_NAME_LENGTH];
    int quantity;
};

void add_product(struct product *products, int count, char *name, int quantity) {
    if (count >= MAX_PRODUCTS) {
        printf("Error: Reached maximum number of products.\n");
        return;
    }

    strncpy(products[count].name, name, MAX_NAME_LENGTH);
    products[count].quantity = quantity;
    count++;
}

void remove_product(struct product *products, int count, char *name) {
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(products[i].name, name) == 0) {
            memmove(&products[i], &products[i+1], (count - i - 1) * sizeof(struct product));
            count--;
            break;
        }
    }
}

void update_quantity(struct product *products, int count, char *name, int quantity) {
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            break;
        }
    }
}

void display_products(struct product *products, int count) {
    int i;

    for (i = 0; i < count; i++) {
        printf("%s: %d\n", products[i].name, products[i].quantity);
    }
}

int main() {
    struct product products[MAX_PRODUCTS];
    int count = 0;

    add_product(products, count, "Apples", 100);
    add_product(products, count, "Oranges", 200);
    add_product(products, count, "Bananas", 300);

    display_products(products, count);

    remove_product(products, count, "Oranges");

    display_products(products, count);

    update_quantity(products, count, "Apples", 150);

    display_products(products, count);

    return 0;
}