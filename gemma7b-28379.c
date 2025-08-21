//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 10
#define MAX_TRANSACTIONS 50

typedef struct Customer {
    char name[50];
    int account_number;
    double balance;
} Customer;

typedef struct Transaction {
    int id;
    char description[50];
    double amount;
    struct Customer *customer;
} Transaction;

Customer customers[MAX_CUSTOMERS];
Transaction transactions[MAX_TRANSACTIONS];

void create_customer(char *name, int account_number, double balance) {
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

void create_transaction(char *description, double amount, int customer_account_number) {
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        if (transactions[i].id == 0) {
            transactions[i].id = i + 1;
            strcpy(transactions[i].description, description);
            transactions[i].amount = amount;

            for (int j = 0; j < MAX_CUSTOMERS; j++) {
                if (customers[j].account_number == customer_account_number) {
                    transactions[i].customer = &customers[j];
                    break;
                }
            }

            return;
        }
    }

    printf("Error: Transaction limit reached.\n");
}

void print_customer_statement(int customer_account_number) {
    double total_amount = 0;

    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        if (transactions[i].customer->account_number == customer_account_number) {
            printf("Transaction ID: %d\n", transactions[i].id);
            printf("Description: %s\n", transactions[i].description);
            printf("Amount: %.2lf\n", transactions[i].amount);
            total_amount += transactions[i].amount;
        }
    }

    printf("Total amount: %.2lf\n", total_amount);
}

int main() {
    create_customer("John Doe", 123456, 1000.0);
    create_customer("Jane Doe", 654321, 2000.0);

    create_transaction("Purchase of groceries", 500.0, 123456);
    create_transaction("Payment to utility bill", 200.0, 654321);

    print_customer_statement(123456);

    return 0;
}