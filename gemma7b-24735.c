//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 100

typedef struct Customer {
    char name[50];
    int account_number;
    double balance;
} Customer;

Customer customers[MAX_CUSTOMERS];

void add_customer(char *name, int account_number, double balance) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == 0) {
            customers[i].account_number = account_number;
            strcpy(customers[i].name, name);
            customers[i].balance = balance;
            return;
        }
    }

    printf("Error: Maximum number of customers reached.\n");
}

void view_customer(int account_number) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == account_number) {
            printf("Name: %s\n", customers[i].name);
            printf("Account Number: %d\n", customers[i].account_number);
            printf("Balance: %.2lf\n", customers[i].balance);
            return;
        }
    }

    printf("Error: Customer not found.\n");
}

void transfer_money(int account_number_from, int account_number_to, double amount) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == account_number_from) {
            if (customers[i].balance >= amount) {
                customers[i].balance -= amount;
                customers[i].balance += amount;
                printf("Transfer successful.\n");
                return;
            } else {
                printf("Insufficient funds.\n");
            }
        }
    }

    printf("Error: Customer not found.\n");
}

int main() {
    add_customer("John Doe", 12345, 1000.0);
    add_customer("Jane Doe", 67890, 2000.0);
    view_customer(12345);
    transfer_money(12345, 67890, 500.0);
    view_customer(12345);

    return 0;
}