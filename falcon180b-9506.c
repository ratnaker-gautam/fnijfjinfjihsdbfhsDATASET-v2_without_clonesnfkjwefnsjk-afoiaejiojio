//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    float balance;
} Account;

typedef struct {
    char description[100];
    float amount;
    int account_index;
} Transaction;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void add_account(char* name, float balance) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(char* description, float amount, int account_index) {
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].account_index = account_index;
    num_transactions++;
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
        printf("%s ($%.2f) for account %s\n", transactions[i].description, transactions[i].amount, accounts[transactions[i].account_index].name);
    }
}

int main() {
    add_account("Checking", 1000.00);
    add_account("Savings", 5000.00);

    add_transaction("Deposit", 200.00, 0);
    add_transaction("Withdrawal", 50.00, 0);
    add_transaction("Interest", 10.00, 0);
    add_transaction("Transfer", 300.00, 1);

    print_accounts();
    print_transactions();

    return 0;
}