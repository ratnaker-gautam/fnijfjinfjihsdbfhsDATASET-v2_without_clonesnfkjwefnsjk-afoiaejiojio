//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_TRANSACTIONS 100
#define MAX_CATEGORIES 10

typedef struct {
    char category[MAX_CATEGORIES];
    float amount;
    int transactionId;
} Transaction;

typedef struct {
    char name[50];
    float balance;
    Transaction transactions[MAX_TRANSACTIONS];
    int numTransactions;
} Account;

void initializeAccount(Account *account, const char *name) {
    strcpy(account->name, name);
    account->balance = 0.0f;
    account->numTransactions = 0;
}

void addTransaction(Account *account, const char *category, float amount) {
    if (account->numTransactions >= MAX_TRANSACTIONS) {
        printf("Error: Max number of transactions reached.\n");
        return;
    }

    strcpy(account->transactions[account->numTransactions].category, category);
    account->transactions[account->numTransactions].amount = amount;
    account->transactions[account->numTransactions].transactionId = account->numTransactions;

    account->balance += amount;
    account->numTransactions++;
}

void printTransaction(const Transaction *transaction) {
    printf("%s: %.2f\n", transaction->category, transaction->amount);
}

void printTransactions(const Account *account) {
    for (int i = 0; i < account->numTransactions; i++) {
        printTransaction(&account->transactions[i]);
    }
}

void printAccount(const Account *account) {
    printf("%s:\n", account->name);
    printf("Balance: %.2f\n", account->balance);
    printTransactions(account);
}

int main() {
    Account checkingAccount;
    initializeAccount(&checkingAccount, "Checking");

    addTransaction(&checkingAccount, "Groceries", 50.0f);
    addTransaction(&checkingAccount, "Gasoline", 30.0f);
    addTransaction(&checkingAccount, "Utilities", 100.0f);

    printAccount(&checkingAccount);

    return 0;
}