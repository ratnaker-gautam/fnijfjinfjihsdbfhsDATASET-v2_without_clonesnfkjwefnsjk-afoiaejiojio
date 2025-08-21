//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: interoperable
#include <stdio.h>
#include <string.h>

#define MAX_CUSTOMERS 10

typedef struct Customer {
    char name[50];
    int account_number;
    double balance;
} Customer;

Customer customers[MAX_CUSTOMERS];

void add_customer(char *name, int account_number, double balance) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == 0) {
            strcpy(customers[i].name, name);
            customers[i].account_number = account_number;
            customers[i].balance = balance;
            return;
        }
    }

    printf("Error: Maximum number of customers reached.\n");
}

void transfer_money(int account_number_from, int account_number_to, double amount) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == account_number_from) {
            customers[i].balance -= amount;
            for (int j = 0; j < MAX_CUSTOMERS; j++) {
                if (customers[j].account_number == account_number_to) {
                    customers[j].balance += amount;
                }
            }
            return;
        }
    }

    printf("Error: Account number not found.\n");
}

int main() {
    add_customer("John Doe", 123456, 1000);
    add_customer("Jane Doe", 654321, 2000);
    transfer_money(123456, 654321, 500);

    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        printf("Name: %s, Account Number: %d, Balance: %.2lf\n", customers[i].name, customers[i].account_number, customers[i].balance);
    }

    return 0;
}