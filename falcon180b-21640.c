//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1000

typedef struct item {
    char name[100];
    int quantity;
    int price;
} Item;

typedef struct order {
    char customer[100];
    int order_number;
    int order_date;
    int order_month;
    int order_year;
    Item items[MAX_SIZE];
    int num_items;
} Order;

void add_item(Item* item, char* name, int quantity, int price) {
    strcpy(item->name, name);
    item->quantity = quantity;
    item->price = price;
}

void add_order(Order* order, char* customer, int order_number, int order_date, int order_month, int order_year, int num_items, Item items[MAX_SIZE]) {
    strcpy(order->customer, customer);
    order->order_number = order_number;
    order->order_date = order_date;
    order->order_month = order_month;
    order->order_year = order_year;
    order->num_items = num_items;
    for (int i = 0; i < num_items; i++) {
        order->items[i] = items[i];
    }
}

void print_item(Item item) {
    printf("Name: %s\nQuantity: %d\nPrice: $%d\n", item.name, item.quantity, item.price);
}

void print_order(Order order) {
    printf("Customer: %s\nOrder Number: %d\nOrder Date: %d/%d/%d\n", order.customer, order.order_number, order.order_date, order.order_month, order.order_year);
    printf("Items:\n");
    for (int i = 0; i < order.num_items; i++) {
        print_item(order.items[i]);
    }
}

int main() {
    Item item1;
    add_item(&item1, "Surrealist Painting", 1, 1000);

    Order order1;
    char customer1[100] = "Dali Museum";
    add_order(&order1, customer1, 12345, 1, 1, 2022, 1, &item1);

    print_order(order1);

    return 0;
}