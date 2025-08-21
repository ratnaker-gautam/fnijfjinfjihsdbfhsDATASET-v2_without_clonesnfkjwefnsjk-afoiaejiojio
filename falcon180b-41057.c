//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100
#define MAX_ACCOUNTS 10
#define MAX_CATEGORIES 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[MAX_SIZE];
    double balance;
    int account_num;
} account;

typedef struct {
    char name[MAX_SIZE];
    int account_num;
} category;

typedef struct {
    char description[MAX_SIZE];
    double amount;
    int category_num;
} transaction;

int num_accounts = 0;
account accounts[MAX_ACCOUNTS];

int num_categories = 0;
category categories[MAX_CATEGORIES];

int num_transactions = 0;
transaction transactions[MAX_TRANSACTIONS];

void add_account(char* name, double balance, int account_num) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    accounts[num_accounts].account_num = account_num;
    num_accounts++;
}

void add_category(char* name, int account_num) {
    strcpy(categories[num_categories].name, name);
    categories[num_categories].account_num = account_num;
    num_categories++;
}

void add_transaction(char* description, double amount, int category_num) {
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].amount = amount;
    transactions[num_transactions].category_num = category_num;
    num_transactions++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s - Balance: $%.2f - Account Number: %d\n", accounts[i].name, accounts[i].balance, accounts[i].account_num);
    }
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s - Account Number: %d\n", categories[i].name, categories[i].account_num);
    }
}

void print_transactions() {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s - Amount: $%.2f - Category: %s\n", transactions[i].description, transactions[i].amount, categories[transactions[i].category_num].name);
    }
}

int main() {
    add_account("Checking Account", 1000.00, 1);
    add_account("Savings Account", 5000.00, 2);
    add_category("Groceries", 1);
    add_category("Entertainment", 1);
    add_transaction("Grocery Shopping", 100.00, 0);
    add_transaction("Movie Night", 25.00, 1);
    print_accounts();
    print_categories();
    print_transactions();
    return 0;
}