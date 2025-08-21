//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

struct item {
    char name[50];
    double price;
};

struct cart {
    int num_items;
    struct item items[MAX_ITEMS];
};

void add_item(struct cart* cart, char* name, double price) {
    int i;
    for (i = 0; i < cart->num_items; i++) {
        if (strcmp(cart->items[i].name, name) == 0) {
            cart->items[i].price += price;
            return;
        }
    }
    if (cart->num_items >= MAX_ITEMS) {
        printf("Error: Cart is full.\n");
        return;
    }
    strcpy(cart->items[cart->num_items].name, name);
    cart->items[cart->num_items].price = price;
    cart->num_items++;
}

void remove_item(struct cart* cart, char* name) {
    int i;
    for (i = 0; i < cart->num_items; i++) {
        if (strcmp(cart->items[i].name, name) == 0) {
            cart->items[i].price = 0;
            cart->num_items--;
            return;
        }
    }
    printf("Error: Item not found.\n");
}

void print_cart(struct cart* cart) {
    int i;
    printf("Cart:\n");
    for (i = 0; i < cart->num_items; i++) {
        if (cart->items[i].price > 0) {
            printf("%s: $%.2f\n", cart->items[i].name, cart->items[i].price);
        }
    }
}

int main() {
    struct cart cart;
    cart.num_items = 0;

    add_item(&cart, "Apple", 1.00);
    add_item(&cart, "Banana", 0.50);
    add_item(&cart, "Orange", 0.75);

    print_cart(&cart);

    remove_item(&cart, "Banana");

    print_cart(&cart);

    return 0;
}