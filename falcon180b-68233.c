//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

struct item {
    char name[100];
    double price;
};

struct cart {
    int num_items;
    struct item items[MAX_ITEMS];
};

void add_item(struct cart *cart, char *name, double price) {
    if (cart->num_items >= MAX_ITEMS) {
        printf("Error: Cart is full.\n");
        return;
    }

    struct item item = {
       .name = name,
       .price = price
    };

    strcpy(cart->items[cart->num_items].name, item.name);
    cart->items[cart->num_items].price = item.price;
    cart->num_items++;
}

void remove_item(struct cart *cart, int index) {
    if (index < 0 || index >= cart->num_items) {
        printf("Error: Invalid item index.\n");
        return;
    }

    cart->num_items--;

    for (int i = index; i < cart->num_items; i++) {
        strcpy(cart->items[i].name, cart->items[i+1].name);
        cart->items[i].price = cart->items[i+1].price;
    }
}

void print_cart(struct cart *cart) {
    printf("Cart:\n");

    for (int i = 0; i < cart->num_items; i++) {
        printf("%s - $%.2f\n", cart->items[i].name, cart->items[i].price);
    }
}

int main() {
    struct cart cart = {0};

    add_item(&cart, "Laptop", 1000.00);
    add_item(&cart, "Monitor", 200.00);

    print_cart(&cart);

    remove_item(&cart, 0);

    print_cart(&cart);

    return 0;
}