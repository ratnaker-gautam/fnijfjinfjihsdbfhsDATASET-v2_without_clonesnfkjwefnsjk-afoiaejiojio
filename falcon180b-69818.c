//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ACCOUNTS 10
#define MAX_CATEGORIES 20
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    double balance;
} account_t;

typedef struct {
    char name[50];
    int index;
} category_t;

typedef struct {
    char description[100];
    double amount;
    int category_index;
} transaction_t;

int num_accounts = 0;
account_t accounts[MAX_ACCOUNTS];

int num_categories = 0;
category_t categories[MAX_CATEGORIES];

int num_transactions = 0;
transaction_t transactions[MAX_TRANSACTIONS];

void add_account(char* name, double balance) {
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Sorry, you can only have %d accounts.\n", MAX_ACCOUNTS);
        return;
    }

    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_category(char* name) {
    if (num_categories >= MAX_CATEGORIES) {
        printf("Sorry, you can only have %d categories.\n", MAX_CATEGORIES);
        return;
    }

    strcpy(categories[num_categories].name, name);
    num_categories++;
}

void add_transaction(char* description, double amount, int category_index) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Sorry, you can only have %d transactions.\n", MAX_TRANSACTIONS);
        return;
    }

    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].category_index = category_index;
    num_transactions++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s\n", categories[i].name);
    }
}

void print_transactions() {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s: $%.2f (%s)\n", transactions[i].description, transactions[i].amount, categories[transactions[i].category_index].name);
    }
}

int main() {
    add_account("Checking", 1000.00);
    add_account("Savings", 5000.00);
    add_category("Groceries");
    add_category("Entertainment");
    add_transaction("Grocery Shopping", 50.00, 0);
    add_transaction("Movie Night", 20.00, 1);

    print_accounts();
    print_categories();
    print_transactions();

    return 0;
}