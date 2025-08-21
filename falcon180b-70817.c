//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: intelligent
#include <stdio.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    float balance;
} Account;

typedef struct {
    char type[50];
    char description[100];
    float amount;
    Account* from;
    Account* to;
} Transaction;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void add_account(char* name, float balance) {
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Cannot add more than %d accounts.\n", MAX_ACCOUNTS);
        return;
    }

    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

int find_account(char* name) {
    for (int i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_transaction(char* type, char* description, float amount, Account* from, Account* to) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Cannot add more than %d transactions.\n", MAX_TRANSACTIONS);
        return;
    }

    strcpy(transactions[num_transactions].type, type);
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].from = from;
    transactions[num_transactions].to = to;
    num_transactions++;
}

void print_transactions() {
    for (int i = 0; i < num_transactions; i++) {
        printf("%s: %s - %.2f\n", transactions[i].type, transactions[i].description, transactions[i].amount);
    }
}

int main() {
    add_account("Checking", 1000.00);
    add_account("Savings", 5000.00);

    Account* checking = find_account("Checking");
    Account* savings = find_account("Savings");

    add_transaction("Transfer", "Moving money between accounts", 200.00, checking, savings);

    print_transactions();

    return 0;
}