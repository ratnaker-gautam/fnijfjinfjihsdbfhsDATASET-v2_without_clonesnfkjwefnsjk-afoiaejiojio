//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>

struct item {
    int code;
    char name[50];
    float price;
    int quantity;
};

struct order {
    int order_id;
    char date[20];
    char time[20];
    struct item items[20];
    int item_count;
    float total_price;
};

void add_item(struct order *order, struct item item) {
    order->items[order->item_count] = item;
    order->item_count++;
}

void calculate_total(struct order *order) {
    float total = 0;
    for (int i = 0; i < order->item_count; i++) {
        total += order->items[i].price * order->items[i].quantity;
    }
    order->total_price = total;
}

void print_order(struct order order) {
    printf("Order ID: %d\n", order.order_id);
    printf("Date: %s\n", order.date);
    printf("Time: %s\n", order.time);
    printf("Items:\n");
    for (int i = 0; i < order.item_count; i++) {
        printf("\t%d %s %.2f %d\n", order.items[i].code, order.items[i].name, order.items[i].price, order.items[i].quantity);
    }
    printf("Total Price: %.2f\n", order.total_price);
}

int main() {
    struct order order;
    order.order_id = 1;
    strcpy(order.date, "2022-08-23");
    strcpy(order.time, "12:30:00");
    order.item_count = 0;
    order.total_price = 0;

    struct item item1;
    item1.code = 1;
    strcpy(item1.name, "Coffee");
    item1.price = 1.50;
    item1.quantity = 2;

    add_item(&order, item1);

    struct item item2;
    item2.code = 2;
    strcpy(item2.name, "Tea");
    item2.price = 1.25;
    item2.quantity = 1;

    add_item(&order, item2);

    calculate_total(&order);

    print_order(order);

    return 0;
}