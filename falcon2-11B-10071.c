//Falcon2-11B DATASET v1.0 Category: Cafe Billing System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 10
#define MAX_ITEM_LENGTH 50

typedef struct item {
    char name[MAX_ITEM_LENGTH];
    double price;
    int quantity;
} Item;

typedef struct order {
    Item items[MAX_ITEMS];
    int num_items;
    double total_price;
} Order;

void create_item(Item *item, char name[], double price, int quantity) {
    strcpy(item->name, name);
    item->price = price;
    item->quantity = quantity;
}

void create_order(Order *order) {
    order->num_items = 0;
    order->total_price = 0.0;
}

void add_item_to_order(Order *order, Item *item) {
    if (order->num_items >= MAX_ITEMS) {
        printf("Order is full, cannot add item.\n");
        return;
    }

    if (item->quantity <= 0) {
        printf("Item quantity must be greater than 0.\n");
        return;
    }

    if (order->total_price + item->price * item->quantity > 10000.0) {
        printf("Item price plus quantity is greater than 10000. Cannot add item.\n");
        return;
    }

    strcpy(order->items[order->num_items].name, item->name);
    order->items[order->num_items].price = item->price;
    order->items[order->num_items].quantity = item->quantity;
    order->total_price += item->price * item->quantity;

    order->num_items++;
}

void print_order(Order order) {
    printf("Order Summary\n");
    printf("Item Name\tQuantity\tPrice\tTotal Price\n");
    for (int i = 0; i < order.num_items; i++) {
        printf("%s\t%d\t%.2f\t%.2f\n",
               order.items[i].name,
               order.items[i].quantity,
               order.items[i].price,
               order.total_price);
    }
}

int main() {
    srand(time(NULL));

    Item items[] = {
        {"Milk", 100, 3},
        {"Eggs", 50, 5},
        {"Bread", 30, 2},
        {"Cheese", 20, 1},
        {"Juice", 40, 1}
    };

    Order order;
    create_order(&order);

    for (int i = 0; i < sizeof(items) / sizeof(Item); i++) {
        Item item = items[i];
        add_item_to_order(&order, &item);
    }

    print_order(order);

    return 0;
}