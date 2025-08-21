//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_CUSTOMERS 5

typedef struct Item {
    char name[20];
    int price;
    int quantity;
} Item;

typedef struct Customer {
    char name[20];
    int customer_id;
    int total_spent;
} Customer;

Item items[MAX_ITEMS];
Customer customers[MAX_CUSTOMERS];

void addItem(Item item) {
    int i = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            items[i] = item;
            break;
        }
    }
}

void addCustomer(Customer customer) {
    int i = 0;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].name[0] == '\0') {
            customers[i] = customer;
            break;
        }
    }
}

void calculateTotal(Customer customer) {
    int i = 0;
    int total = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            int quantity = items[i].quantity;
            total += items[i].price * quantity;
        }
    }
    customer.total_spent = total;
}

int main() {
    Item item1 = {"Coffee", 50, 10};
    Item item2 = {"Tea", 40, 8};
    Item item3 = {"Juice", 30, 6};

    Customer customer1 = {"John Doe", 1, 0};
    Customer customer2 = {"Jane Doe", 2, 0};

    addItem(item1);
    addItem(item2);
    addItem(item3);

    addCustomer(customer1);
    addCustomer(customer2);

    calculateTotal(customer1);
    calculateTotal(customer2);

    printf("Customer 1 name: %s\n", customers[0].name);
    printf("Customer 1 total spent: %d\n", customers[0].total_spent);

    printf("Customer 2 name: %s\n", customers[1].name);
    printf("Customer 2 total spent: %d\n", customers[1].total_spent);

    return 0;
}