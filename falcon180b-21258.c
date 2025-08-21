//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 50

struct item {
    char name[50];
    float price;
};

struct customer {
    char name[50];
    int id;
};

struct order {
    int order_id;
    struct customer customer;
    struct item items[MAX_ITEMS];
    int num_items;
};

struct order create_order(int id, struct customer customer) {
    struct order order;
    order.order_id = id;
    order.customer = customer;
    order.num_items = 0;
    return order;
}

void add_item(struct order *order, struct item item) {
    if (order->num_items < MAX_ITEMS) {
        order->items[order->num_items++] = item;
    } else {
        printf("Order is full\n");
    }
}

float calculate_total(struct order order) {
    float total = 0;
    for (int i = 0; i < order.num_items; i++) {
        total += order.items[i].price;
    }
    return total;
}

void print_order(struct order order) {
    printf("Order ID: %d\n", order.order_id);
    printf("Customer: %s (%d)\n", order.customer.name, order.customer.id);
    printf("Items:\n");
    for (int i = 0; i < order.num_items; i++) {
        printf("- %s: $%.2f\n", order.items[i].name, order.items[i].price);
    }
    printf("Total: $%.2f\n", calculate_total(order));
}

int main() {
    struct customer customer1;
    customer1.id = 1;
    strcpy(customer1.name, "John Doe");

    struct customer customer2;
    customer2.id = 2;
    strcpy(customer2.name, "Jane Smith");

    struct item item1;
    item1.name[0] = '\0';
    item1.price = 3.99;

    struct item item2;
    item2.name[0] = '\0';
    item2.price = 2.49;

    struct order order1 = create_order(1, customer1);
    add_item(&order1, item1);
    add_item(&order1, item2);

    struct order order2 = create_order(2, customer2);
    add_item(&order2, item1);

    print_order(order1);
    print_order(order2);

    return 0;
}