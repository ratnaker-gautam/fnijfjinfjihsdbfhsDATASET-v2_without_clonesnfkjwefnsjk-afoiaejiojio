//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_DESCRIPTION_LEN 255

typedef struct item {
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    float price;
    int quantity;
} item_t;

typedef struct order {
    item_t items[MAX_ITEMS];
    int num_items;
    float total_price;
} order_t;

void add_item_to_order(order_t *order, item_t item) {
    if (order->num_items < MAX_ITEMS) {
        order->items[order->num_items++] = item;
    }
}

void print_order(order_t order) {
    printf("Order Details:\n");
    for (int i = 0; i < order.num_items; i++) {
        printf("Item: %s\n", order.items[i].name);
        printf("Description: %s\n", order.items[i].description);
        printf("Price: $%.2f\n", order.items[i].price);
        printf("Quantity: %d\n", order.items[i].quantity);
        printf("\n");
    }
    printf("Total Price: $%.2f\n", order.total_price);
}

int main() {
    item_t coffee = {"Cafe Latte", "A delicious blend of espresso and steamed milk", 3.50, 2};
    item_t tea = {"Earl Grey Tea", "A classic black tea with a delicate aroma", 2.50, 1};
    item_t pastry = {"Croissant", "A flaky and buttery pastry", 3.00, 3};

    order_t order;
    order.num_items = 0;
    order.total_price = 0.00;

    add_item_to_order(&order, coffee);
    add_item_to_order(&order, tea);
    add_item_to_order(&order, pastry);

    order.total_price = 0.00;
    for (int i = 0; i < order.num_items; i++) {
        order.total_price += order.items[i].price * order.items[i].quantity;
    }

    print_order(order);

    return 0;
}