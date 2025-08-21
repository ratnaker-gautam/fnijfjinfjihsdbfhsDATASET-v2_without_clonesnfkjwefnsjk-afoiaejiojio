//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100
#define MAX_CATEGORIES 20

typedef struct {
    char name[50];
    float balance;
} Account;

typedef struct {
    char name[50];
    float amount;
    char category[50];
} Transaction;

typedef struct {
    char name[50];
    int count;
} Category;

int num_accounts = 0;
int num_transactions = 0;
int num_categories = 0;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];
Category categories[MAX_CATEGORIES];

void add_account(char* name, float balance) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(char* name, float amount, char* category) {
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
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s: $%.2f (%s)\n", transactions[i].name, transactions[i].amount, transactions[i].category);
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

    add_transaction("Groceries", 100.00, "Food");
    add_transaction("Gas", 50.00, "Transportation");
    add_transaction("Rent", 800.00, "Housing");

    print_accounts();
    print_transactions();

    add_category("Food");
    add_category("Transportation");
    add_category("Housing");

    print_categories();
}