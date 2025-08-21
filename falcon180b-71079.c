//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    double balance;
} Account;

typedef struct {
    char description[100];
    Account from;
    Account to;
    double amount;
    char date[20];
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

void add_transaction(char* description, Account from, Account to, double amount, char* date) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].from = from;
    transactions[num_transactions].to = to;
    transactions[num_transactions].amount = amount;
    strcpy(transactions[num_transactions].date, date);
    num_transactions++;
}

void display_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void display_transactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("From %s to %s on %s: $%.2f\n", transactions[i].from.name, transactions[i].to.name, transactions[i].date, transactions[i].amount);
    }
}

int main() {
    add_account("Checking", 1000.00);
    add_account("Savings", 5000.00);
    add_transaction("Paycheck", accounts[0], accounts[1], 2000.00, "2022-01-01");
    add_transaction("Rent", accounts[1], accounts[0], 1000.00, "2022-01-15");
    display_accounts();
    display_transactions();
    return 0;
}