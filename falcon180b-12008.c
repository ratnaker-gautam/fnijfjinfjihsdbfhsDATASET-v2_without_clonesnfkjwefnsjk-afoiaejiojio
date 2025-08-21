//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: minimalist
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
    Account from;
    Account to;
    char description[100];
    double amount;
} Transaction;

int num_accounts;
Account accounts[MAX_ACCOUNTS];
int num_transactions;
Transaction transactions[MAX_TRANSACTIONS];

void add_account(char* name, double balance) {
    num_accounts++;
    strcpy(accounts[num_accounts-1].name, name);
    accounts[num_accounts-1].balance = balance;
}

void add_transaction(Account from, Account to, char* description, double amount) {
    num_transactions++;
    strcpy(transactions[num_transactions-1].from.name, from.name);
    strcpy(transactions[num_transactions-1].to.name, to.name);
    strcpy(transactions[num_transactions-1].description, description);
    transactions[num_transactions-1].from.balance -= amount;
    transactions[num_transactions-1].to.balance += amount;
}

void print_accounts() {
    printf("Accounts:\n");
    for(int i=0; i<num_accounts; i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    for(int i=0; i<num_transactions; i++) {
        printf("%s -> %s: $%.2f (%s)\n", transactions[i].from.name, transactions[i].to.name, transactions[i].amount, transactions[i].description);
    }
}

void main() {
    // Example usage
    add_account("Checking", 1000.00);
    add_account("Savings", 5000.00);
    add_transaction(accounts[0], accounts[1], "Transfer", 200.00);
    add_transaction(accounts[1], accounts[0], "Transfer", 100.00);
    print_accounts();
    print_transactions();
}