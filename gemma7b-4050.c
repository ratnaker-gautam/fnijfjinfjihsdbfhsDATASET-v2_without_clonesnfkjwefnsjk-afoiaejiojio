//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

#define MAX_CUSTOMERS 10

typedef struct Customer {
    char name[20];
    int table_number;
    double total_bill;
} Customer;

Customer customers[MAX_CUSTOMERS];

void add_customer(char name[], int table_number, double total_bill) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].name[0] == '\0') {
            strcpy(customers[i].name, name);
            customers[i].table_number = table_number;
            customers[i].total_bill = total_bill;
            return;
        }
    }
    printf("Error: Maximum number of customers reached.\n");
}

void calculate_bill(double item_price, int quantity) {
    double total_cost = item_price * quantity;
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (strcmp(customers[i].name, "Guest") != 0) {
            customers[i].total_bill += total_cost;
        }
    }
}

void print_bill() {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].name[0] != '\0') {
            printf("Customer: %s, Table Number: %d, Total Bill: %.2lf\n", customers[i].name, customers[i].table_number, customers[i].total_bill);
        }
    }
}

int main() {
    add_customer("John Doe", 1, 50.0);
    add_customer("Jane Doe", 2, 20.0);
    add_customer("Guest", 3, 30.0);

    calculate_bill(10.0, 2);
    calculate_bill(20.0, 1);

    print_bill();

    return 0;
}