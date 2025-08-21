//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000
#define MAX_CATEGORIES 50
#define MAX_BUDGET_ITEMS 100

typedef struct {
    char name[50];
    float balance;
} Account;

typedef struct {
    int account_index;
    char category[50];
    float amount;
} Transaction;

typedef struct {
    char name[50];
    float amount;
} BudgetItem;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

int num_categories = 0;
char categories[MAX_CATEGORIES][50];

int num_budget_items = 0;
BudgetItem budget_items[MAX_BUDGET_ITEMS];

void add_account(char* name, float balance) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(int account_index, char* category, float amount) {
    strcpy(transactions[num_transactions].category, category);
    transactions[num_transactions].account_index = account_index;
    transactions[num_transactions].amount = amount;
    num_transactions++;
}

void add_category(char* name) {
    strcpy(categories[num_categories], name);
    num_categories++;
}

void add_budget_item(char* name, float amount) {
    strcpy(budget_items[num_budget_items].name, name);
    budget_items[num_budget_items].amount = amount;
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
        printf("%s - $%.2f (%s)\n", transactions[i].category, transactions[i].amount, accounts[transactions[i].account_index].name);
    }
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s\n", categories[i]);
    }
}

void print_budget_items() {
    printf("Budget Items:\n");
    for (int i = 0; i < num_budget_items; i++) {
        printf("%s - $%.2f\n", budget_items[i].name, budget_items[i].amount);
    }
}

int main() {
    add_account("Checking", 1000.00);
    add_account("Savings", 5000.00);

    add_category("Groceries");
    add_category("Entertainment");

    add_transaction(0, "Groceries", 50.00);
    add_transaction(1, "Entertainment", 25.00);

    add_budget_item("Groceries", 200.00);
    add_budget_item("Entertainment", 100.00);

    print_accounts();
    print_transactions();
    print_categories();
    print_budget_items();

    return 0;
}