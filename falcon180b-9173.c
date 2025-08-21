//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

// Item structure
struct item {
    char name[50];
    float price;
};

// Shopping cart structure
struct cart {
    int num_items;
    struct item items[MAX_ITEMS];
};

// Function to add an item to the cart
void add_item(struct cart *cart, char *name, float price) {
    if (cart->num_items >= MAX_ITEMS) {
        printf("Error: Cart is full.\n");
        return;
    }

    strcpy(cart->items[cart->num_items].name, name);
    cart->items[cart->num_items].price = price;
    cart->num_items++;
}

// Function to remove an item from the cart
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

// Function to calculate the total price of items in the cart
float calculate_total(struct cart *cart) {
    float total = 0;
    for (int i = 0; i < cart->num_items; i++) {
        total += cart->items[i].price;
    }
    return total;
}

// Function to print the cart contents
void print_cart(struct cart *cart) {
    printf("Cart Contents:\n");
    for (int i = 0; i < cart->num_items; i++) {
        printf("%s - $%.2f\n", cart->items[i].name, cart->items[i].price);
    }
}

int main() {
    struct cart cart;
    cart.num_items = 0;

    // Example usage
    add_item(&cart, "Coffee", 2.50);
    add_item(&cart, "Pastry", 3.00);
    print_cart(&cart);
    printf("Total: $%.2f\n", calculate_total(&cart));

    remove_item(&cart, 0);
    print_cart(&cart);
    printf("Total: $%.2f\n", calculate_total(&cart));

    return 0;
}