//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct item {
    char name[50];
    int quantity;
    float price;
};

struct order {
    struct item items[100];
    int num_items;
    float total;
};

void add_item(struct order *order, char *name, int quantity, float price) {
    strcpy(order->items[order->num_items].name, name);
    order->items[order->num_items].quantity = quantity;
    order->items[order->num_items].price = price;
    order->num_items++;
}

void print_order(struct order *order) {
    printf("Order Summary:\n");
    for (int i = 0; i < order->num_items; i++) {
        printf("%s x%d: $%.2f\n", order->items[i].name, order->items[i].quantity, order->items[i].price * order->items[i].quantity);
    }
    printf("Total: $%.2f\n", order->total);
}

void calculate_total(struct order *order) {
    order->total = 0;
    for (int i = 0; i < order->num_items; i++) {
        order->total += order->items[i].price * order->items[i].quantity;
    }
}

int main() {
    struct order order;
    order.num_items = 0;
    order.total = 0;

    // Add items to the order
    add_item(&order, "Coffee", 2, 2.50);
    add_item(&order, "Tea", 1, 1.50);
    add_item(&order, "Muffin", 1, 3.00);

    // Calculate the total
    calculate_total(&order);

    // Print the order
    print_order(&order);

    return 0;
}