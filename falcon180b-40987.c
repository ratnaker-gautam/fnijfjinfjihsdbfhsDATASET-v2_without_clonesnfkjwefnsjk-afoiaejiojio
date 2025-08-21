//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    int balance;
} Account;

typedef struct {
    char description[100];
    int amount;
} Transaction;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void add_account(char* name, int balance) {
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

int get_account_index(char* name) {
    for (int i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_transaction(char* description, int amount, char* account_name) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    int account_index = get_account_index(account_name);
    if (account_index == -1) {
        printf("Error: Account not found.\n");
        return;
    }
    accounts[account_index].balance += amount;
    num_transactions++;
}

void display_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s: $%d\n", accounts[i].name, accounts[i].balance);
    }
}

void display_transactions() {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s: $%d\n", transactions[i].description, transactions[i].amount);
    }
}

int main() {
    add_account("Checking", 1000);
    add_account("Savings", 5000);
    add_transaction("Salary", 2000, "Checking");
    add_transaction("Rent", -1000, "Checking");
    display_accounts();
    display_transactions();
    return 0;
}