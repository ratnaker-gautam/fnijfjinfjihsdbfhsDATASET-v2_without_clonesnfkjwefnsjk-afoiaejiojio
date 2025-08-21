//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    double balance;
    double interest_rate;
} account;

typedef struct {
    char description[50];
    double amount;
    int account_from;
    int account_to;
} transaction;

account accounts[MAX_ACCOUNTS];
transaction transactions[MAX_TRANSACTIONS];
int num_accounts = 0;
int num_transactions = 0;

void add_account(char *name, double balance, double interest_rate) {
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: maximum number of accounts reached\n");
        return;
    }
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    accounts[num_accounts].interest_rate = interest_rate;
    num_accounts++;
}

void add_transaction(char *description, double amount, int account_from, int account_to) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: maximum number of transactions reached\n");
        return;
    }
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].account_from = account_from;
    transactions[num_transactions].account_to = account_to;
    num_transactions++;
}

void print_accounts() {
    for (int i = 0; i < num_accounts; i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    for (int i = 0; i < num_transactions; i++) {
        printf("%s: $%.2f from %s to %s\n", transactions[i].description, transactions[i].amount, accounts[transactions[i].account_from].name, accounts[transactions[i].account_to].name);
    }
}

int main() {
    add_account("Checking", 1000.00, 0.01);
    add_account("Savings", 2000.00, 0.02);
    add_account("Credit Card", -500.00, 0.15);

    add_transaction("Deposit", 500.00, 0, 1);
    add_transaction("Withdrawal", 200.00, 1, 0);
    add_transaction("Payment", 100.00, 2, 1);

    print_accounts();
    print_transactions();

    return 0;
}