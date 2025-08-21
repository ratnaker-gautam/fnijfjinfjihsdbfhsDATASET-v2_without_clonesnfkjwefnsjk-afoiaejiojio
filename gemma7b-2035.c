//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: Cyberpunk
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
    int account_number;
    double total_spent;
} Customer;

Item items[MAX_ITEMS];
Customer customers[MAX_CUSTOMERS];

void addItem(Item item) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, item.name);
            items[i].quantity = item.quantity;
            items[i].price = item.price;
            return;
        }
    }

    printf("Error: Item limit reached.\n");
}

void addCustomer(Customer customer) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].name[0] == '\0') {
            strcpy(customers[i].name, customer.name);
            customers[i].account_number = customer.account_number;
            customers[i].total_spent = customer.total_spent;
            return;
        }
    }

    printf("Error: Customer limit reached.\n");
}

void updateItemQuantity(Item item, int new_quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, item.name) == 0) {
            items[i].quantity = new_quantity;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void updateCustomerTotalSpent(Customer customer, double new_total_spent) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (strcmp(customers[i].name, customer.name) == 0) {
            customers[i].total_spent = new_total_spent;
            return;
        }
    }

    printf("Error: Customer not found.\n");
}

int main() {
    Item item1 = {"Plasma Cutter", 10, 50.0};
    addItem(item1);

    Customer customer1 = {"John Doe", 123456, 200.0};
    addCustomer(customer1);

    updateItemQuantity(item1, 15);
    updateCustomerTotalSpent(customer1, 300.0);

    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("Item name: %s, Quantity: %d, Price: %.2lf\n", items[i].name, items[i].quantity, items[i].price);
    }

    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        printf("Customer name: %s, Account number: %d, Total spent: %.2lf\n", customers[i].name, customers[i].account_number, customers[i].total_spent);
    }

    return 0;
}