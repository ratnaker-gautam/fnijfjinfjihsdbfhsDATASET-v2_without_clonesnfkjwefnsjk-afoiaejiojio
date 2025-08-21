//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 30

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
    float total_price;
} Order;

Order create_order() {
    Order order;
    order.num_items = 0;
    order.total_price = 0.0;
    return order;
}

void add_item(Order *order, Item item) {
    order->items[order->num_items] = item;
    order->num_items++;
    order->total_price += item.quantity * item.price;
}

void print_order(Order order) {
    printf("Order Details:\n");
    for (int i = 0; i < order.num_items; i++) {
        printf("%s x %d @ $%.2f\n", order.items[i].name, order.items[i].quantity, order.items[i].price);
    }
    printf("Total: $%.2f\n", order.total_price);
}

int main() {
    Order order = create_order();

    Item coffee = { "Coffee", 2, 2.5 };
    add_item(&order, coffee);

    Item tea = { "Tea", 1, 1.8 };
    add_item(&order, tea);

    Item pastry = { "Pastry", 3, 1.2 };
    add_item(&order, pastry);

    print_order(order);

    return 0;
}