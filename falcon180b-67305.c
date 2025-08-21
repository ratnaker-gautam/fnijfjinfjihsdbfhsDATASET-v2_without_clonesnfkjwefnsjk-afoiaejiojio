//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100
#define MAX_CATEGORIES 10

typedef struct {
    char name[50];
    float balance;
} account_t;

typedef struct {
    char name[50];
    int category;
    float amount;
} transaction_t;

int num_accounts = 0;
account_t accounts[MAX_ACCOUNTS];

int num_transactions = 0;
transaction_t transactions[MAX_TRANSACTIONS];

int num_categories = 0;
char categories[MAX_CATEGORIES][50];

void add_account(char* name, float balance) {
    accounts[num_accounts] = (account_t) {
       .name = name,
       .balance = balance
    };
    num_accounts++;
}

void add_transaction(char* name, int category, float amount) {
    transactions[num_transactions] = (transaction_t) {
       .name = name,
       .category = category,
       .amount = amount
    };
    num_transactions++;
}

void add_category(char* name) {
    strcpy(categories[num_categories], name);
    num_categories++;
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
        printf("%s: $%.2f (%s)\n", transactions[i].name, transactions[i].amount, categories[transactions[i].category]);
    }
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s\n", categories[i]);
    }
}

int main() {
    add_account("Checking", 1000);
    add_account("Savings", 5000);
    add_category("Groceries");
    add_category("Entertainment");

    add_transaction("Paycheck", 0, 2000);
    add_transaction("Rent", 1, -1000);
    add_transaction("Groceries", 0, -200);
    add_transaction("Movie Ticket", 1, -20);

    print_accounts();
    print_transactions();
    print_categories();

    return 0;
}