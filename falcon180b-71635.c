//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100
#define MAX_CATEGORIES 20

typedef struct {
    char name[50];
    float balance;
} account_t;

typedef struct {
    char description[100];
    float amount;
    char category[50];
} transaction_t;

typedef struct {
    char name[50];
    int count;
} category_t;

account_t accounts[MAX_ACCOUNTS];
transaction_t transactions[MAX_TRANSACTIONS];
category_t categories[MAX_CATEGORIES];

int num_accounts = 0;
int num_transactions = 0;
int num_categories = 0;

void add_account(char* name, float balance) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(char* description, float amount, char* category) {
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    strcpy(transactions[num_transactions].category, category);
    num_transactions++;
}

void add_category(char* name) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].count = 0;
    num_categories++;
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
        printf("%s: $%.2f (%s)\n", transactions[i].description, transactions[i].amount, transactions[i].category);
    }
}

void print_categories() {
    printf("\nCategories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s: %d transactions\n", categories[i].name, categories[i].count);
    }
}

void main() {
    add_account("Checking", 1000.00);
    add_account("Savings", 5000.00);

    add_category("Groceries");
    add_category("Entertainment");

    add_transaction("Paycheck", 2000.00, "Checking");
    add_transaction("Rent", -1000.00, "Checking");
    add_transaction("Dinner with friends", -50.00, "Entertainment");
    add_transaction("Gas", -75.00, "Groceries");

    print_accounts();
    print_transactions();
    print_categories();
}