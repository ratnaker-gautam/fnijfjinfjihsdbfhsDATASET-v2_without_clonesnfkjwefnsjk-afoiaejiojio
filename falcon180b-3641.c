//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100
#define MAX_CATEGORIES 10
#define MAX_BUDGET_ITEMS 10

struct account {
    char name[50];
    double balance;
};

struct transaction {
    char description[100];
    double amount;
    int category;
};

struct budget_item {
    char name[50];
    double amount;
};

struct account accounts[MAX_ACCOUNTS];
int num_accounts = 0;

struct transaction transactions[MAX_TRANSACTIONS];
int num_transactions = 0;

struct budget_item budget[MAX_BUDGET_ITEMS];
int num_budget_items = 0;

void add_account(char *name, double balance) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(char *description, double amount, int category) {
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].category = category;
    num_transactions++;
}

void add_budget_item(char *name, double amount) {
    strcpy(budget[num_budget_items].name, name);
    budget[num_budget_items].amount = amount;
    num_budget_items++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s: $%.2f (%d)\n", transactions[i].description, transactions[i].amount, transactions[i].category);
    }
}

void print_budget() {
    printf("Budget:\n");
    for (int i = 0; i < num_budget_items; i++) {
        printf("%s: $%.2f\n", budget[i].name, budget[i].amount);
    }
}

int main() {
    // Example usage
    add_account("Checking", 1000.00);
    add_account("Savings", 5000.00);
    add_transaction("Groceries", 100.00, 1);
    add_transaction("Rent", 800.00, 2);
    add_budget_item("Food", 300.00);
    add_budget_item("Rent", 800.00);

    print_accounts();
    print_transactions();
    print_budget();

    return 0;
}