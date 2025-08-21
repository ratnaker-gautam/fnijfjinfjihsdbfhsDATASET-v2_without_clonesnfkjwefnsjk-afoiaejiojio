//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 50
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int balance;
} Account;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int amount;
    char category[MAX_AMOUNT_LENGTH];
} Transaction;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void add_account(char* name, int balance) {
    accounts[num_accounts].name[0] = '\0';
    strncat(accounts[num_accounts].name, name, MAX_NAME_LENGTH-1);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(char* name, int amount, char* category) {
    transactions[num_transactions].name[0] = '\0';
    strncat(transactions[num_transactions].name, name, MAX_NAME_LENGTH-1);
    transactions[num_transactions].amount = amount;
    strncat(transactions[num_transactions].category, category, MAX_AMOUNT_LENGTH-1);
    num_transactions++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("Name: %s, Balance: $%d\n", accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("Name: %s, Amount: $%d, Category: %s\n", transactions[i].name, transactions[i].amount, transactions[i].category);
    }
}

int main() {
    add_account("Checking", 1000);
    add_account("Savings", 5000);
    add_transaction("Groceries", 200, "Food");
    add_transaction("Gas", 50, "Transportation");
    add_transaction("Rent", 800, "Housing");
    add_transaction("Salary", 3000, "Income");

    print_accounts();
    print_transactions();

    return 0;
}