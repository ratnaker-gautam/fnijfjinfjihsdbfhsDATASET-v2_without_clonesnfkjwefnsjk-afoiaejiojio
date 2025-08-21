//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double balance;
} Account;

typedef struct {
    Account from;
    Account to;
    double amount;
    char description[MAX_NAME_LENGTH];
} Transaction;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];
int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void add_account(char* name, double balance) {
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Too many accounts.\n");
        return;
    }
    strncpy(accounts[num_accounts].name, name, MAX_NAME_LENGTH);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(Account from, Account to, double amount, char* description) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Too many transactions.\n");
        return;
    }
    transactions[num_transactions].from = from;
    transactions[num_transactions].to = to;
    transactions[num_transactions].amount = amount;
    strncpy(transactions[num_transactions].description, description, MAX_NAME_LENGTH);
    num_transactions++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("From %s to %s: $%.2f - %s\n", transactions[i].from.name, transactions[i].to.name, transactions[i].amount, transactions[i].description);
    }
}

void main() {
    // Example usage
    add_account("Checking", 1000);
    add_account("Savings", 5000);
    add_transaction(accounts[0], accounts[1], 200, "Transfer");
    add_transaction(accounts[1], accounts[0], 100, "Withdrawal");
    print_accounts();
    print_transactions();
}