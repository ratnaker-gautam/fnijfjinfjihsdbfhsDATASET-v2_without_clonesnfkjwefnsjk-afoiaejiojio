//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: realistic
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
    char description[100];
    double amount;
    Account* from_account;
    Account* to_account;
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

int find_account_index(char* name) {
    for (int i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_transaction(char* description, double amount, Account* from_account, Account* to_account) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].from_account = from_account;
    transactions[num_transactions].to_account = to_account;
    num_transactions++;
}

void show_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s - $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void show_transactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s - $%.2f from %s to %s\n", transactions[i].description, transactions[i].amount, transactions[i].from_account->name, transactions[i].to_account->name);
    }
}

int main() {
    add_account("Checking", 1000.00);
    add_account("Savings", 5000.00);
    show_accounts();

    add_transaction("Paycheck", 2000.00, &accounts[0], &accounts[1]);
    add_transaction("Rent", -1000.00, &accounts[1], &accounts[0]);
    show_transactions();

    return 0;
}