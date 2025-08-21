//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    double balance;
} Account;

typedef struct {
    char description[MAX_DESCRIPTION_LENGTH];
    double amount;
    int account_index;
} Transaction;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void add_account(char* name, char* description, double balance) {
    strcpy(accounts[num_accounts].name, name);
    strcpy(accounts[num_accounts].description, description);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(char* description, double amount, int account_index) {
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].account_index = account_index;
    num_transactions++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s - %s - $%.2f\n", accounts[i].name, accounts[i].description, accounts[i].balance);
    }
}

void print_transactions() {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s - $%.2f - %s\n", transactions[i].description, transactions[i].amount, accounts[transactions[i].account_index].name);
    }
}

void main() {
    // Add accounts
    add_account("Checking", "Primary checking account", 5000.00);
    add_account("Savings", "Savings account", 10000.00);

    // Add transactions
    add_transaction("Paycheck", 3000.00, 0);
    add_transaction("Groceries", -200.00, 0);
    add_transaction("Rent", -1000.00, 0);
    add_transaction("Transfer to savings", -2000.00, 0);
    add_transaction("Transfer from savings", 2000.00, 1);

    // Print accounts
    print_accounts();

    // Print transactions
    print_transactions();

    return 0;
}