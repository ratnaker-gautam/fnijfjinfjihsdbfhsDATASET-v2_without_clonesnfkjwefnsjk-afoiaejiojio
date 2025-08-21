//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEM_NAME_LENGTH 100
#define MAX_ITEM_QUANTITY 1000
#define MAX_ITEM_PRICE 1000.00

struct item {
    char name[MAX_ITEM_NAME_LENGTH];
    int quantity;
    double price;
};

struct cart {
    int num_items;
    struct item items[MAX_ITEM_QUANTITY];
};

void add_item(struct cart* cart, const char* name, int quantity, double price) {
    if (cart->num_items >= MAX_ITEM_QUANTITY) {
        printf("Error: Cart is full.\n");
        return;
    }

    strncpy(cart->items[cart->num_items].name, name, MAX_ITEM_NAME_LENGTH);
    cart->items[cart->num_items].quantity = quantity;
    cart->items[cart->num_items].price = price;

    cart->num_items++;
}

void remove_item(struct cart* cart, int index) {
    if (index < 0 || index >= cart->num_items) {
        printf("Error: Invalid item index.\n");
        return;
    }

    cart->num_items--;

    for (int i = index; i < cart->num_items; i++) {
        strcpy(cart->items[i].name, cart->items[i+1].name);
        cart->items[i].quantity = cart->items[i+1].quantity;
        cart->items[i].price = cart->items[i+1].price;
    }
}

void print_cart(const struct cart* cart) {
    printf("Cart:\n");
    printf("Items: %d\n", cart->num_items);

    for (int i = 0; i < cart->num_items; i++) {
        printf("Item %d:\n", i+1);
        printf("Name: %s\n", cart->items[i].name);
        printf("Quantity: %d\n", cart->items[i].quantity);
        printf("Price: $%.2f\n\n", cart->items[i].price);
    }
}

int main() {
    struct cart cart;
    cart.num_items = 0;

    add_item(&cart, "Aspirin", 100, 0.10);
    add_item(&cart, "Ibuprofen", 50, 0.20);
    add_item(&cart, "Tylenol", 25, 0.30);

    print_cart(&cart);

    remove_item(&cart, 1);

    print_cart(&cart);

    return 0;
}