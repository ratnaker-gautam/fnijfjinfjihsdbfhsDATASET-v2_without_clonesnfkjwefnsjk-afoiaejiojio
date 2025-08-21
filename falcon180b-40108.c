//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000
#define MAX_NAME_LENGTH 50

typedef struct {
    int account_number;
    char name[MAX_NAME_LENGTH];
    double balance;
} Account;

typedef struct {
    int account_number_from;
    int account_number_to;
    double amount;
    char description[MAX_NAME_LENGTH];
} Transaction;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void add_account(int account_number, char* name, double balance) {
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }

    accounts[num_accounts].account_number = account_number;
    strncpy(accounts[num_accounts].name, name, MAX_NAME_LENGTH);
    accounts[num_accounts].balance = balance;

    num_accounts++;
}

void add_transaction(int account_number_from, int account_number_to, double amount, char* description) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }

    transactions[num_transactions].account_number_from = account_number_from;
    transactions[num_transactions].account_number_to = account_number_to;
    transactions[num_transactions].amount = amount;
    strncpy(transactions[num_transactions].description, description, MAX_NAME_LENGTH);

    num_transactions++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%d: %s | Balance: $%.2f\n", accounts[i].account_number, accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%d -> %d: $%.2f | %s\n", transactions[i].account_number_from, transactions[i].account_number_to, transactions[i].amount, transactions[i].description);
    }
}

int main() {
    add_account(12345, "John Doe", 1000);
    add_account(67890, "Jane Smith", 500);

    add_transaction(12345, 67890, 200, "Transfer");

    print_accounts();
    print_transactions();

    return 0;
}