//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float cost;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
} ShoppingCart;

void add_item(ShoppingCart* cart, char* name, float cost) {
    if (cart->num_items >= MAX_ITEMS) {
        printf("Error: Cart is full.\n");
        return;
    }

    strcpy(cart->items[cart->num_items].name, name);
    cart->items[cart->num_items].cost = cost;
    cart->num_items++;
}

void remove_item(ShoppingCart* cart, int index) {
    if (index < 0 || index >= cart->num_items) {
        printf("Error: Invalid item index.\n");
        return;
    }

    cart->num_items--;
    for (int i = index; i < cart->num_items; i++) {
        strcpy(cart->items[i].name, cart->items[i+1].name);
        cart->items[i].cost = cart->items[i+1].cost;
    }
}

void print_cart(ShoppingCart* cart) {
    printf("Cart Contents:\n");
    for (int i = 0; i < cart->num_items; i++) {
        printf("%d. %s - $%.2f\n", i+1, cart->items[i].name, cart->items[i].cost);
    }
}

int main() {
    ShoppingCart cart;
    cart.num_items = 0;

    add_item(&cart, "Apples", 1.99);
    add_item(&cart, "Bananas", 2.49);
    add_item(&cart, "Oranges", 3.99);

    print_cart(&cart);

    remove_item(&cart, 1);

    print_cart(&cart);

    return 0;
}