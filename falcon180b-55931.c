//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double balance;
} Account;

typedef struct {
    char description[MAX_NAME_LENGTH];
    double amount;
    int account_index;
} Transaction;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void add_account(char* name, double balance) {
    strncpy(accounts[num_accounts].name, name, MAX_NAME_LENGTH);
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

void add_transaction(char* description, double amount, int account_index) {
    strncpy(transactions[num_transactions].description, description, MAX_NAME_LENGTH);
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].account_index = account_index;
    num_transactions++;
}

void print_transactions() {
    printf("TRANSACTIONS:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("Description: %s\n", transactions[i].description);
        printf("Amount: $%.2f\n", transactions[i].amount);
        printf("Account: %s\n\n", accounts[transactions[i].account_index].name);
    }
}

int main() {
    add_account("Checking", 5000.00);
    add_account("Savings", 10000.00);

    add_transaction("Groceries", 150.00, 0);
    add_transaction("Rent", 1000.00, 0);
    add_transaction("Electric Bill", 75.00, 0);
    add_transaction("Gas Bill", 50.00, 0);

    print_transactions();

    return 0;
}