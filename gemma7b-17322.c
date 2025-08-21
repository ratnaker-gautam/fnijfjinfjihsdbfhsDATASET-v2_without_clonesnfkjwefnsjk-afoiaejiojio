//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: configurable
#include <stdio.h>
#include <string.h>

#define MAX_CUSTOMERS 10
#define MAX_TRANSACTIONS 100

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

    printf("Error: Maximum number of customers reached.\n");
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

    printf("Error: Maximum number of transactions reached.\n");
}

int main() {
    add_customer("John Doe", 123456, 1000.0);
    add_customer("Jane Doe", 654321, 2000.0);

    add_transaction(1, "Purchase of groceries", 500.0, 123456);
    add_transaction(2, "Payment of bills", 200.0, 654321);

    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        printf("Customer name: %s, Account number: %d, Balance: %.2lf\n", customers[i].name, customers[i].account_number, customers[i].balance);
    }

    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        printf("Transaction ID: %d, Description: %s, Amount: %.2lf, Customer: %s\n", transactions[i].transaction_id, transactions[i].description, transactions[i].amount, transactions[i].customer->name);
    }

    return 0;
}