//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000
#define MAX_CATEGORIES 50

typedef struct {
    char name[50];
    int balance;
} Account;

typedef struct {
    char name[50];
    int amount;
    char category[50];
} Transaction;

typedef struct {
    char name[50];
    int count;
} Category;

int num_accounts;
Account accounts[MAX_ACCOUNTS];

int num_transactions;
Transaction transactions[MAX_TRANSACTIONS];

int num_categories;
Category categories[MAX_CATEGORIES];

void initialize() {
    num_accounts = 0;
    num_transactions = 0;
    num_categories = 0;
}

void add_account(char* name, int balance) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(char* name, int amount, char* category) {
    strcpy(transactions[num_transactions].name, name);
    transactions[num_transactions].amount = amount;
    strcpy(transactions[num_transactions].category, category);
    num_transactions++;
}

void add_category(char* name) {
    strcpy(categories[num_categories].name, name);
    num_categories++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s: $%d\n", accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s: $%d (%s)\n", transactions[i].name, transactions[i].amount, transactions[i].category);
    }
}

void print_categories() {
    printf("\nCategories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s\n", categories[i].name);
    }
}

int main() {
    initialize();

    add_account("Checking", 1000);
    add_account("Savings", 5000);

    add_transaction("Salary", 2000, "Income");
    add_transaction("Groceries", -150, "Expense");
    add_transaction("Rent", -1000, "Expense");

    add_category("Income");
    add_category("Expense");

    print_accounts();
    print_transactions();
    print_categories();

    return 0;
}