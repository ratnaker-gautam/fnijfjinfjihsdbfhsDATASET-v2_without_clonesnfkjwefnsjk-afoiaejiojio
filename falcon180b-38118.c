//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: lively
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

int num_accounts = 0;
int num_transactions = 0;
Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];

void add_account(char* name, double balance) {
    num_accounts++;
    strcpy(accounts[num_accounts - 1].name, name);
    accounts[num_accounts - 1].balance = balance;
}

void add_transaction(char* description, double amount, int account_index) {
    num_transactions++;
    strcpy(transactions[num_transactions - 1].description, description);
    transactions[num_transactions - 1].amount = amount;
    transactions[num_transactions - 1].account_index = account_index;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s - $%.2f (%s)\n", transactions[i].description, transactions[i].amount, accounts[transactions[i].account_index].name);
    }
}

int main() {
    // Example usage
    add_account("Checking", 1000.00);
    add_account("Savings", 5000.00);
    add_transaction("Groceries", 150.00, 0);
    add_transaction("Rent", 800.00, 0);
    add_transaction("Dining Out", 75.00, 0);
    add_transaction("Gas", 50.00, 0);
    add_transaction("Shopping", 200.00, 1);

    print_accounts();
    print_transactions();

    return 0;
}