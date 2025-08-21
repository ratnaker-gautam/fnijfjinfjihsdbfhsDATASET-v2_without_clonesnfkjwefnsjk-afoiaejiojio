//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000

typedef struct {
    char name[50];
    int balance;
} account_t;

typedef struct {
    char description[100];
    int amount;
    char account_name[50];
} transaction_t;

int num_accounts = 0;
account_t accounts[MAX_ACCOUNTS];

int num_transactions = 0;
transaction_t transactions[MAX_TRANSACTIONS];

void add_account(char* name) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = 0;
    num_accounts++;
}

void add_transaction(char* description, int amount, char* account_name) {
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    strcpy(transactions[num_transactions].account_name, account_name);
    num_transactions++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s: $%d\n", accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s (%s) $%d\n", transactions[i].description, transactions[i].account_name, transactions[i].amount);
    }
}

void transfer_money(char* from_account, char* to_account, int amount) {
    for (int i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].name, from_account) == 0) {
            accounts[i].balance -= amount;
            add_transaction("Transfer", amount, to_account);
            break;
        }
    }
    for (int i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].name, to_account) == 0) {
            accounts[i].balance += amount;
            break;
        }
    }
}

int main() {
    add_account("Checking");
    add_account("Savings");
    add_transaction("Initial Deposit", 1000, "Checking");
    add_transaction("Paycheck", 2000, "Checking");
    transfer_money("Checking", "Savings", 500);
    print_accounts();
    print_transactions();
    return 0;
}