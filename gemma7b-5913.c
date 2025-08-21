//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 50

typedef struct Item {
    char name[50];
    int quantity;
    double price;
} Item;

typedef struct Customer {
    char name[50];
    int customer_id;
    double total_spent;
} Customer;

Item items[MAX_ITEMS];
Customer customers[MAX_CUSTOMERS];

void add_item(Item item) {
    int i = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, item.name);
            items[i].quantity = item.quantity;
            items[i].price = item.price;
            return;
        }
    }

    printf("Error: Item limit reached.\n");
}

void add_customer(Customer customer) {
    int i = 0;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].name[0] == '\0') {
            strcpy(customers[i].name, customer.name);
            customers[i].customer_id = customer.customer_id;
            customers[i].total_spent = customer.total_spent;
            return;
        }
    }

    printf("Error: Customer limit reached.\n");
}

void update_item_quantity(Item item, int new_quantity) {
    int i = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, item.name) == 0) {
            items[i].quantity = new_quantity;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void update_customer_total_spent(Customer customer, double new_total_spent) {
    int i = 0;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (strcmp(customers[i].name, customer.name) == 0) {
            customers[i].total_spent = new_total_spent;
            return;
        }
    }

    printf("Error: Customer not found.\n");
}

int main() {
    Item item1 = {"Item A", 10, 20.0};
    add_item(item1);

    Customer customer1 = {"Customer A", 1, 100.0};
    add_customer(customer1);

    update_item_quantity(item1, 15);
    update_customer_total_spent(customer1, 150.0);

    printf("Item name: %s, Quantity: %d, Price: %.2lf\n", items[0].name, items[0].quantity, items[0].price);
    printf("Customer name: %s, Total spent: %.2lf\n", customers[0].name, customers[0].total_spent);

    return 0;
}