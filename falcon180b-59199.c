//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_CATEGORIES 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    float balance;
} account;

typedef struct {
    char name[50];
    float amount;
    int account_index;
} transaction;

int num_accounts;
account accounts[MAX_ACCOUNTS];

int num_categories;
char categories[MAX_CATEGORIES][50];

int num_transactions;
transaction transactions[MAX_TRANSACTIONS];

void add_account(char* name, float balance) {
    num_accounts++;
    strcpy(accounts[num_accounts-1].name, name);
    accounts[num_accounts-1].balance = balance;
}

void add_category(char* name) {
    num_categories++;
    strcpy(categories[num_categories-1], name);
}

void add_transaction(char* name, float amount, int account_index) {
    num_transactions++;
    strcpy(transactions[num_transactions-1].name, name);
    transactions[num_transactions-1].amount = amount;
    transactions[num_transactions-1].account_index = account_index;
}

void display_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void display_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s\n", categories[i]);
    }
}

void display_transactions() {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s: $%.2f (%s)\n", transactions[i].name, transactions[i].amount, accounts[transactions[i].account_index].name);
    }
}

void main() {
    add_account("Checking", 1000);
    add_account("Savings", 5000);
    add_category("Groceries");
    add_category("Entertainment");
    add_transaction("Groceries", 50, 0);
    add_transaction("Entertainment", 25, 1);
    display_accounts();
    display_categories();
    display_transactions();
}