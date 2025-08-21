//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100
#define MAX_TRANSACTION_NAME_LENGTH 50
#define MAX_ACCOUNT_NAME_LENGTH 50
#define MAX_CATEGORY_NAME_LENGTH 50

typedef struct {
    char name[MAX_ACCOUNT_NAME_LENGTH];
    double balance;
} Account;

typedef struct {
    char name[MAX_TRANSACTION_NAME_LENGTH];
    char category[MAX_CATEGORY_NAME_LENGTH];
    double amount;
    Account* account;
} Transaction;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];

int num_accounts = 0;
int num_transactions = 0;

void add_account(char* name, double balance) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(char* name, char* category, double amount, Account* account) {
    strcpy(transactions[num_transactions].name, name);
    strcpy(transactions[num_transactions].category, category);
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].account = account;
    num_transactions++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s - $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s - $%.2f - %s\n", transactions[i].name, transactions[i].amount, transactions[i].category);
    }
}

int main() {
    add_account("Checking", 1000);
    add_account("Savings", 5000);
    add_transaction("Groceries", "Food", 50, &accounts[0]);
    add_transaction("Rent", "Housing", 1000, &accounts[0]);
    add_transaction("Gas", "Transportation", 25, &accounts[1]);
    print_accounts();
    print_transactions();
    return 0;
}