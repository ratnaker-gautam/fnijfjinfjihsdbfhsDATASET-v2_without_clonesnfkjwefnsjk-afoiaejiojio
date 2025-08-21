//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_ITEM_NAME_LEN 50

typedef struct {
    char name[MAX_ITEM_NAME_LEN];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
    float total_price;
} Order;

void add_item(Order *order, char *name, int quantity, float price) {
    if (order->num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }
    strcpy(order->items[order->num_items].name, name);
    order->items[order->num_items].quantity = quantity;
    order->items[order->num_items].price = price;
    order->num_items++;
    order->total_price += quantity * price;
}

void print_order(Order *order) {
    printf("Order details:\n");
    for (int i = 0; i < order->num_items; i++) {
        printf("%s x %d = %.2f\n", order->items[i].name, order->items[i].quantity, order->items[i].quantity * order->items[i].price);
    }
    printf("Total price: %.2f\n", order->total_price);
}

int main() {
    Order order;
    order.num_items = 0;
    order.total_price = 0.0;

    add_item(&order, "Coffee", 2, 2.50);
    add_item(&order, "Tea", 1, 1.50);
    add_item(&order, "Cake", 1, 3.00);

    print_order(&order);

    return 0;
}