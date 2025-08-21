//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_ORDERS 100

typedef struct Item {
    char name[20];
    float price;
    int quantity;
} Item;

typedef struct Order {
    char customer_name[20];
    int order_id;
    Item items[MAX_ITEMS];
    float total_price;
} Order;

Order orders[MAX_ORDERS] = {0};

void addItem(Item item) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (orders[0].items[i].name[0] == '\0') {
            strcpy(orders[0].items[i].name, item.name);
            orders[0].items[i].price = item.price;
            orders[0].items[i].quantity = item.quantity;
            return;
        }
    }
    printf("Error: Item limit exceeded.\n");
}

void placeOrder(Order order) {
    for (int i = 0; i < MAX_ORDERS; i++) {
        if (orders[i].customer_name[0] == '\0') {
            strcpy(orders[i].customer_name, order.customer_name);
            orders[i].order_id = order.order_id;
            memcpy(orders[i].items, order.items, MAX_ITEMS * sizeof(Item));
            orders[i].total_price = order.total_price;
            return;
        }
    }
    printf("Error: Order limit exceeded.\n");
}

int main() {
    Item item1 = {"Apple", 10.0, 10};
    addItem(item1);

    Order order1 = {"John Doe", 1, {"Banana", 12.0, 5}, 150.0};
    placeOrder(order1);

    for (int i = 0; i < MAX_ORDERS; i++) {
        if (orders[i].customer_name[0] != '\0') {
            printf("Customer name: %s\n", orders[i].customer_name);
            printf("Order ID: %d\n", orders[i].order_id);
            printf("Items:\n");
            for (int j = 0; j < MAX_ITEMS; j++) {
                if (orders[i].items[j].name[0] != '\0') {
                    printf("Name: %s, Price: %.2f, Quantity: %d\n", orders[i].items[j].name, orders[i].items[j].price, orders[i].items[j].quantity);
                }
            }
            printf("Total price: %.2f\n", orders[i].total_price);
            printf("\n");
        }
    }

    return 0;
}