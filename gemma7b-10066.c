//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to store item information
typedef struct item {
    char name[50];
    int quantity;
    double price;
} item_t;

// Define a function to add an item to the cart
void add_item(item_t *items, int *cart_size, item_t item) {
    items[*cart_size] = item;
    (*cart_size)++;
}

// Define a function to calculate the total cost of the items in the cart
double calculate_total_cost(item_t *items, int cart_size) {
    double total_cost = 0;
    for (int i = 0; i < cart_size; i++) {
        total_cost += items[i].quantity * items[i].price;
    }
    return total_cost;
}

// Define a function to print the items in the cart
void print_cart(item_t *items, int cart_size) {
    printf("Items in the cart:\n");
    for (int i = 0; i < cart_size; i++) {
        printf("%s - %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

// Define a function to checkout
void checkout(item_t *items, int cart_size) {
    double total_cost = calculate_total_cost(items, cart_size);
    printf("Total cost: $%.2f\n", total_cost);
    printf("Payment received: $%.2f\n", total_cost);
    printf("Change: $%.2f\n", total_cost - total_cost);
}

int main() {
    // Create an array of items
    item_t items[] = {
        {"Coffee", 2, 3.50},
        {"Tea", 1, 2.50},
        {"Juice", 0, 1.50}
    };

    // Create a variable to store the size of the cart
    int cart_size = 0;

    // Add items to the cart
    add_item(items, &cart_size, items[0]);
    add_item(items, &cart_size, items[1]);

    // Print the items in the cart
    print_cart(items, cart_size);

    // Checkout
    checkout(items, cart_size);

    return 0;
}