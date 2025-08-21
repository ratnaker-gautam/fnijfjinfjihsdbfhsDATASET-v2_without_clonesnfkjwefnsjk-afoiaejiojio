//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ACCOUNTS 10
#define MAX_CATEGORIES 10
#define MAX_TRANSACTIONS 100
#define MAX_CATEGORY_NAME_LEN 50
#define MAX_ACCOUNT_NAME_LEN 50
#define MAX_TRANSACTION_NAME_LEN 100

typedef struct {
    char name[MAX_ACCOUNT_NAME_LEN];
    double balance;
} Account;

typedef struct {
    char name[MAX_CATEGORY_NAME_LEN];
    int num_transactions;
    double total_amount;
} Category;

typedef struct {
    char name[MAX_TRANSACTION_NAME_LEN];
    double amount;
    char account_name[MAX_ACCOUNT_NAME_LEN];
    char category_name[MAX_CATEGORY_NAME_LEN];
} Transaction;

int num_accounts = 0;
int num_categories = 0;
int num_transactions = 0;

Account accounts[MAX_ACCOUNTS];
Category categories[MAX_CATEGORIES];
Transaction transactions[MAX_TRANSACTIONS];

void add_account(char* name, double balance) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_category(char* name) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].num_transactions = 0;
    categories[num_categories].total_amount = 0;
    num_categories++;
}

void add_transaction(char* name, double amount, char* account_name, char* category_name) {
    strcpy(transactions[num_transactions].name, name);
    transactions[num_transactions].amount = amount;
    strcpy(transactions[num_transactions].account_name, account_name);
    strcpy(transactions[num_transactions].category_name, category_name);
    num_transactions++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s - $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s - %d transactions, $%.2f total amount\n", categories[i].name, categories[i].num_transactions, categories[i].total_amount);
    }
}

void print_transactions() {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s - $%.2f from %s to %s\n", transactions[i].name, transactions[i].amount, transactions[i].account_name, transactions[i].category_name);
    }
}

void main() {
    add_account("Checking", 1000);
    add_account("Savings", 5000);
    add_category("Groceries");
    add_category("Entertainment");
    add_transaction("Paycheck", 2000, "Checking", "Entertainment");
    add_transaction("Grocery Shopping", 100, "Checking", "Groceries");
    print_accounts();
    print_categories();
    print_transactions();
}