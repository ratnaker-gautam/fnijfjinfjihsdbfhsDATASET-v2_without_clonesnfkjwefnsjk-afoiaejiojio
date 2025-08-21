//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 10
#define MAX_TRANSACTIONS 20

typedef struct Customer {
    char name[50];
    int account_number;
    double balance;
} Customer;

typedef struct Transaction {
    int transaction_id;
    char description[50];
    double amount;
    struct Customer *customer;
} Transaction;

Customer customers[MAX_CUSTOMERS];
Transaction transactions[MAX_TRANSACTIONS];

void add_customer(char *name, int account_number, double balance) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_number == 0) {
            customers[i].account_number = account_number;
            strcpy(customers[i].name, name);
            customers[i].balance = balance;
            return;
        }
    }

    printf("Error: Customer limit reached.\n");
}

void add_transaction(int transaction_id, char *description, double amount, int customer_account_number) {
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        if (transactions[i].transaction_id == 0) {
            transactions[i].transaction_id = transaction_id;
            strcpy(transactions[i].description, description);
            transactions[i].amount = amount;

            for (int j = 0; j < MAX_CUSTOMERS; j++) {
                if (customers[j].account_number == customer_account_number) {
                    transactions[i].customer = &customers[j];
                    return;
                }
            }

            printf("Error: Customer not found.\n");
        }
    }

    printf("Error: Transaction limit reached.\n");
}

void print_customer_statement(int account_number) {
    double total_amount = 0;
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        if (transactions[i].customer->account_number == account_number) {
            total_amount += transactions[i].amount;
        }
    }

    printf("Account Number: %d\n", account_number);
    printf("Name: %s\n", customers[account_number].name);
    printf("Balance: %.2lf\n", customers[account_number].balance);
    printf("Total Transactions: %d\n", total_amount);
    printf("\n");
}

int main() {
    add_customer("John Doe", 123456, 1000.0);
    add_customer("Jane Doe", 654912, 2000.0);

    add_transaction(1, "Purchase of groceries", -50.0, 123456);
    add_transaction(2, "Payment of rent", -200.0, 654912);

    print_customer_statement(123456);
    print_customer_statement(654912);

    return 0;
}