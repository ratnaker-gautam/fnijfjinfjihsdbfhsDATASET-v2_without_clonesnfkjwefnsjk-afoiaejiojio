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
    char description[100];
    double amount;
    int account_index;
} Transaction;

void add_account(Account accounts[], int num_accounts, char* name, double balance) {
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(Transaction transactions[], int num_transactions, char* description, double amount, int account_index) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].account_index = account_index;
    num_transactions++;
}

void display_accounts(Account accounts[], int num_accounts) {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void display_transactions(Transaction transactions[], int num_transactions) {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s: $%.2f (Account %d)\n", transactions[i].description, transactions[i].amount, transactions[i].account_index);
    }
}

void main() {
    Account accounts[MAX_ACCOUNTS];
    int num_accounts = 0;

    add_account(accounts, num_accounts, "Checking", 1000.00);
    add_account(accounts, num_accounts, "Savings", 5000.00);

    Transaction transactions[MAX_TRANSACTIONS];
    int num_transactions = 0;

    add_transaction(transactions, num_transactions, "Salary", 2000.00, 0);
    add_transaction(transactions, num_transactions, "Rent", -800.00, 0);
    add_transaction(transactions, num_transactions, "Groceries", -300.00, 0);

    display_accounts(accounts, num_accounts);
    display_transactions(transactions, num_transactions);
}