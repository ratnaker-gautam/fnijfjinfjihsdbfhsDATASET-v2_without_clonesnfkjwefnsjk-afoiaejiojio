//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100
#define MAX_CATEGORIES 20

typedef struct {
    char name[50];
    double balance;
} Account;

typedef struct {
    char name[50];
    double amount;
    char category[50];
} Transaction;

typedef struct {
    char name[50];
    int count;
} Category;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];
Category categories[MAX_CATEGORIES];

int num_accounts = 0;
int num_transactions = 0;
int num_categories = 0;

void add_account(char* name, double balance) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(char* name, double amount, char* category) {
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
        printf("%s - $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s - $%.2f - %s\n", transactions[i].name, transactions[i].amount, transactions[i].category);
    }
}

void print_categories() {
    printf("\nCategories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s - %d transactions\n", categories[i].name, categories[i].count);
    }
}

int main() {
    add_account("Checking", 1000);
    add_account("Savings", 5000);

    add_transaction("Groceries", 100, "Food");
    add_transaction("Rent", 800, "Housing");
    add_transaction("Utilities", 150, "Bills");
    add_transaction("Entertainment", 50, "Fun");

    print_accounts();
    print_transactions();

    return 0;
}