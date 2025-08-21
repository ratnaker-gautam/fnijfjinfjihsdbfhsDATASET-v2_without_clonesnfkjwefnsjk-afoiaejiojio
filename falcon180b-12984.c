//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    double balance;
} Account;

typedef struct {
    char from_account[50];
    char to_account[50];
    double amount;
    char description[100];
} Transaction;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void add_account(char* name, double balance) {
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }

    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;

    num_accounts++;
}

void add_transaction(char* from_account, char* to_account, double amount, char* description) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }

    strcpy(transactions[num_transactions].from_account, from_account);
    strcpy(transactions[num_transactions].to_account, to_account);
    transactions[num_transactions].amount = amount;
    strcpy(transactions[num_transactions].description, description);

    num_transactions++;
}

void print_transactions() {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s -> %s | %.2f | %s\n", transactions[i].from_account, transactions[i].to_account, transactions[i].amount, transactions[i].description);
    }
}

void print_summary() {
    double total_balance = 0.0;

    printf("\nSummary:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s: %.2f\n", accounts[i].name, accounts[i].balance);
        total_balance += accounts[i].balance;
    }

    printf("Total balance: %.2f\n", total_balance);
}

int main() {
    add_account("Checking", 1000.00);
    add_account("Savings", 5000.00);

    add_transaction("Checking", "Savings", 200.00, "Transfer");
    add_transaction("Checking", "Groceries", -75.50, "Purchase");

    print_transactions();
    print_summary();

    return 0;
}