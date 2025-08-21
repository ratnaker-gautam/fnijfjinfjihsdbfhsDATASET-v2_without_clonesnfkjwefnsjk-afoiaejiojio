//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 50
#define MAX_ORDERS 100
#define MAX_LINE_ITEMS 10

typedef struct item {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct customer {
    char name[50];
    int customer_id;
} Customer;

typedef struct order {
    int order_id;
    Customer customer;
    int num_items;
    Item items[MAX_LINE_ITEMS];
} Order;

Item items[MAX_ITEMS];
int num_items = 0;

void add_item(char* name, int quantity, float price) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Max items reached.\n");
        return;
    }

    strcpy(items[num_items].name, name);
    items[num_items].quantity = quantity;
    items[num_items].price = price;
    num_items++;
}

void remove_item(int index) {
    if (index < 0 || index >= num_items) {
        printf("Error: Invalid item index.\n");
        return;
    }

    num_items--;
    for (int i = index; i < num_items; i++) {
        strcpy(items[i].name, items[i+1].name);
        items[i].quantity = items[i+1].quantity;
        items[i].price = items[i+1].price;
    }
}

void display_items() {
    printf("Items:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s - %d in stock - $%.2f\n", i+1, items[i].name, items[i].quantity, items[i].price);
    }
}

void add_customer(char* name, int customer_id) {
    // TODO
}

void remove_customer(int customer_id) {
    // TODO
}

void display_customers() {
    // TODO
}

void add_order(int customer_id, int num_items, Item items[MAX_LINE_ITEMS]) {
    // TODO
}

void remove_order(int order_id) {
    // TODO
}

void display_orders() {
    // TODO
}

int main() {
    add_item("Aspirin", 100, 5.99);
    add_item("Band-Aids", 50, 3.49);
    add_item("Cough Syrup", 25, 8.99);

    display_items();

    return 0;
}