//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_CUSTOMERS 20

typedef struct Item {
    char name[50];
    double price;
    int quantity;
} Item;

typedef struct Customer {
    char name[50];
    double total_amount;
    int customer_id;
} Customer;

Item items[MAX_ITEMS];
Customer customers[MAX_CUSTOMERS];

void addItem(Item item) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, item.name);
            items[i].price = item.price;
            items[i].quantity = item.quantity;
            return;
        }
    }

    printf("Error: Item limit reached.\n");
}

void addCustomer(Customer customer) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].name[0] == '\0') {
            strcpy(customers[i].name, customer.name);
            customers[i].total_amount = customer.total_amount;
            customers[i].customer_id = i;
            return;
        }
    }

    printf("Error: Customer limit reached.\n");
}

void calculateTotalAmount(Customer customer) {
    double total_amount = 0.0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0' && items[i].quantity > 0) {
            total_amount += items[i].price * items[i].quantity;
        }
    }

    customer.total_amount = total_amount;
}

void printInvoice(Customer customer) {
    printf("Invoice for Customer: %s\n", customer.name);
    printf("Total Amount: $%.2lf\n", customer.total_amount);
    printf("Items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0' && items[i].quantity > 0) {
            printf("%s: $%.2lf x %d\n", items[i].name, items[i].price, items[i].quantity);
        }
    }
}

int main() {
    Item item1 = {"Coffee", 2.50, 5};
    addItem(item1);

    Customer customer1 = {"John Doe", 100.00, 1};
    addCustomer(customer1);

    calculateTotalAmount(customer1);

    printInvoice(customer1);

    return 0;
}