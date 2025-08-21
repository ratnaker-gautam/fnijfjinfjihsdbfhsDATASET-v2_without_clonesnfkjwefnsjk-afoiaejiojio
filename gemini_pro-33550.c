//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int quantity;
    float price;
} item_t;

typedef struct {
    int num_items;
    item_t items[100];
} order_t;

typedef struct {
    int num_orders;
    order_t orders[100];
} cafe_t;

cafe_t cafe;

void add_item(char *name, int quantity, float price) {
    if (cafe.num_orders >= 100) {
        printf("Error: Maximum number of orders reached.\n");
        return;
    }

    order_t *order = &cafe.orders[cafe.num_orders++];
    if (order->num_items >= 100) {
        printf("Error: Maximum number of items per order reached.\n");
        return;
    }

    item_t *item = &order->items[order->num_items++];
    strcpy(item->name, name);
    item->quantity = quantity;
    item->price = price;
}

void print_order(int order_index) {
    if (order_index >= cafe.num_orders) {
        printf("Error: Invalid order index.\n");
        return;
    }

    order_t *order = &cafe.orders[order_index];
    printf("Order %d:\n", order_index + 1);
    for (int i = 0; i < order->num_items; i++) {
        item_t *item = &order->items[i];
        printf(" - %s x %d @ $%.2f\n", item->name, item->quantity, item->price);
    }
}

void print_bill() {
    float total = 0;
    for (int i = 0; i < cafe.num_orders; i++) {
        order_t *order = &cafe.orders[i];
        for (int j = 0; j < order->num_items; j++) {
            item_t *item = &order->items[j];
            total += item->quantity * item->price;
        }
    }

    printf("Total: $%.2f\n", total);
}

int main() {
    // Create a new cafe
    cafe.num_orders = 0;

    // Add some items to the cafe
    add_item("Coffee", 1, 2.50);
    add_item("Tea", 2, 1.50);
    add_item("Cake", 1, 3.00);

    // Print the first order
    print_order(0);

    // Print the bill
    print_bill();

    return 0;
}