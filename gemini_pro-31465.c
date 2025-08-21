//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[32];
    char type[16];
    float balance;
} account_t;

typedef struct {
    char date[16];
    char description[64];
    float amount;
} transaction_t;

account_t accounts[MAX_ACCOUNTS];
transaction_t transactions[MAX_TRANSACTIONS];
int num_accounts = 0;
int num_transactions = 0;

void add_account(char *name, char *type, float balance) {
    strcpy(accounts[num_accounts].name, name);
    strcpy(accounts[num_accounts].type, type);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(char *date, char *description, float amount) {
    strcpy(transactions[num_transactions].date, date);
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    num_transactions++;
}

void print_accounts() {
    for (int i = 0; i < num_accounts; i++) {
        printf("%s %s %.2f\n", accounts[i].name, accounts[i].type, accounts[i].balance);
    }
}

void print_transactions() {
    for (int i = 0; i < num_transactions; i++) {
        printf("%s %s %.2f\n", transactions[i].date, transactions[i].description, transactions[i].amount);
    }
}

int main() {
    add_account("Checking", "checking", 1000.00);
    add_account("Savings", "savings", 2000.00);
    add_transaction("2023-01-01", "Deposit", 500.00);
    add_transaction("2023-01-02", "Withdrawal", 200.00);
    print_accounts();
    print_transactions();
    return 0;
}