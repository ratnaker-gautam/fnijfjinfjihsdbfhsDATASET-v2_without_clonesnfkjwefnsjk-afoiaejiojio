//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_CATEGORIES 20
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    int balance;
} Account;

typedef struct {
    char name[50];
    int category;
} Category;

typedef struct {
    char description[100];
    int amount;
    int category;
} Transaction;

Account accounts[MAX_ACCOUNTS];
Category categories[MAX_CATEGORIES];
Transaction transactions[MAX_TRANSACTIONS];

int num_accounts = 0;
int num_categories = 0;
int num_transactions = 0;

void add_account(char *name, int balance) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_category(char *name, int category) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].category = category;
    num_categories++;
}

void add_transaction(char *description, int amount, int category) {
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].category = category;
    num_transactions++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s: $%d\n", accounts[i].name, accounts[i].balance);
    }
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s: %d\n", categories[i].name, categories[i].category);
    }
}

void print_transactions() {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s: $%d (%d)\n", transactions[i].description, transactions[i].amount, transactions[i].category);
    }
}

int main() {
    // Example usage:
    add_account("Checking", 1000);
    add_account("Savings", 5000);
    add_category("Food", 1);
    add_category("Entertainment", 2);
    add_transaction("Groceries", 100, 1);
    add_transaction("Movie tickets", 20, 2);

    print_accounts();
    print_categories();
    print_transactions();

    return 0;
}