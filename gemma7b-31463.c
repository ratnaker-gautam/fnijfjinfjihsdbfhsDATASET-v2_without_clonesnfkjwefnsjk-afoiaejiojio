//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 10

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

typedef struct Customer {
    char name[20];
    int customer_id;
    Item items[MAX_ITEMS];
    int num_items;
} Customer;

Customer customers[MAX_CUSTOMERS];
Item items[MAX_ITEMS];

void initialize() {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].num_items = 0;
    }

    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].quantity = 0;
    }
}

void add_item(Item item) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            items[i] = item;
            return;
        }
    }

    printf("Error: item limit reached.\n");
}

void remove_item(Item item) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name == item.name) {
            items[i].quantity--;
            return;
        }
    }

    printf("Error: item not found.\n");
}

void add_customer(Customer customer) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].name[0] == '\0') {
            customers[i] = customer;
            return;
        }
    }

    printf("Error: customer limit reached.\n");
}

void remove_customer(Customer customer) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].name == customer.name) {
            customers[i].num_items = 0;
            return;
        }
    }

    printf("Error: customer not found.\n");
}

int main() {
    initialize();

    Item item1 = {"Item 1", 10, 10.0};
    add_item(item1);

    Customer customer1 = {"Customer 1", 1, {"Item 1", 5}, 1};
    add_customer(customer1);

    remove_item(item1);

    customer1.items[0].quantity++;

    remove_customer(customer1);

    return 0;
}