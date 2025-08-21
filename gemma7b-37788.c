//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 100
#define MAX_TRANSACTIONS 1000

typedef struct Customer {
    char name[50];
    int account_no;
    double balance;
} Customer;

typedef struct Transaction {
    int transaction_id;
    char description[200];
    double amount;
    int customer_id;
} Transaction;

Customer customers[MAX_CUSTOMERS];
Transaction transactions[MAX_TRANSACTIONS];

void add_customer(char *name, int account_no, double balance) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_no == 0) {
            strcpy(customers[i].name, name);
            customers[i].account_no = account_no;
            customers[i].balance = balance;
            return;
        }
    }

    printf("Error: Maximum number of customers reached.\n");
}

void add_transaction(int customer_id, char *description, double amount) {
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        if (transactions[i].transaction_id == 0) {
            transactions[i].transaction_id = i;
            strcpy(transactions[i].description, description);
            transactions[i].amount = amount;
            transactions[i].customer_id = customer_id;
            return;
        }
    }

    printf("Error: Maximum number of transactions reached.\n");
}

void view_customer(int account_no) {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].account_no == account_no) {
            printf("Name: %s\n", customers[i].name);
            printf("Account No: %d\n", customers[i].account_no);
            printf("Balance: %.2lf\n", customers[i].balance);
            return;
        }
    }

    printf("Error: Customer not found.\n");
}

void view_transactions(int account_no) {
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        if (transactions[i].customer_id == account_no) {
            printf("Transaction ID: %d\n", transactions[i].transaction_id);
            printf("Description: %s\n", transactions[i].description);
            printf("Amount: %.2lf\n", transactions[i].amount);
            printf("\n");
        }
    }

    printf("No transactions found for this account.\n");
}

int main() {
    add_customer("John Doe", 12345, 1000.0);
    add_customer("Jane Doe", 65432, 2000.0);
    add_transaction(12345, "Purchase of groceries", 500.0);
    add_transaction(65432, "Payment of bills", 200.0);

    view_customer(12345);
    view_transactions(12345);

    return 0;
}