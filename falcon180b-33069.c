//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: satisfied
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
    char name[50];
    char category[50];
    float amount;
    time_t date;
} Transaction;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void add_account() {
    num_accounts++;
}

void remove_account(int index) {
    num_accounts--;
}

void add_transaction() {
    num_transactions++;
}

void remove_transaction(int index) {
    num_transactions--;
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
        printf("%s - %s - $%.2f - %s\n", transactions[i].name, transactions[i].category, transactions[i].amount, ctime(&transactions[i].date));
    }
}

int main() {
    add_account();
    strcpy(accounts[0].name, "Checking");
    accounts[0].balance = 1000.00;

    add_transaction();
    strcpy(transactions[0].name, "Salary");
    strcpy(transactions[0].category, "Income");
    transactions[0].amount = 2000.00;
    transactions[0].date = time(0);

    print_accounts();
    print_transactions();

    remove_account(0);
    remove_transaction(0);

    print_accounts();
    print_transactions();

    return 0;
}