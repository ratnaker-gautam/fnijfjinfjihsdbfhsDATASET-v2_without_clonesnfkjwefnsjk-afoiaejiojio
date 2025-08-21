//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_ORDERS 10

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

typedef struct Order {
    char customer_name[20];
    int order_id;
    Item items[MAX_ITEMS];
    int num_items;
    float total_price;
} Order;

Order orders[MAX_ORDERS];
Item items[MAX_ITEMS];

void initialize_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].quantity = 0;
        items[i].price = 0.0f;
    }
}

void initialize_orders() {
    for (int i = 0; i < MAX_ORDERS; i++) {
        orders[i].customer_name[0] = '\0';
        orders[i].order_id = 0;
        orders[i].num_items = 0;
        orders[i].total_price = 0.0f;
    }
}

void add_item(char *name, int quantity, float price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }
    printf("Error: Item limit reached.\n");
}

void add_order(char *customer_name, int order_id, Item item, int num_items, float total_price) {
    for (int i = 0; i < MAX_ORDERS; i++) {
        if (orders[i].customer_name[0] == '\0') {
            strcpy(orders[i].customer_name, customer_name);
            orders[i].order_id = order_id;
            orders[i].num_items = num_items;
            orders[i].total_price = total_price;
            return;
        }
    }
    printf("Error: Order limit reached.\n");
}

void list_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s: %d, %.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

void list_orders() {
    for (int i = 0; i < MAX_ORDERS; i++) {
        if (orders[i].customer_name[0] != '\0') {
            printf("%s, Order ID: %d, Total Price: %.2f\n", orders[i].customer_name, orders[i].order_id, orders[i].total_price);
        }
    }
}

int main() {
    initialize_items();
    initialize_orders();

    add_item("Paracetamol", 10, 2.0f);
    add_item("Ibuprofen", 15, 2.5f);
    add_item("Tefagen", 20, 3.0f);

    add_order("John Doe", 1, items[0], 2, 10.0f);
    add_order("Jane Doe", 2, items[1], 3, 15.0f);

    list_items();
    list_orders();

    return 0;
}