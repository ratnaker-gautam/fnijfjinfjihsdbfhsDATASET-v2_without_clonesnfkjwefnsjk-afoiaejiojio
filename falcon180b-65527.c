//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100
#define MAX_CATEGORIES 20

typedef struct {
    char name[50];
    double balance;
} Account;

typedef struct {
    int id;
    char name[50];
    double amount;
    char category[50];
} Transaction;

typedef struct {
    char name[50];
    int num_transactions;
} Category;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

int num_categories = 0;
Category categories[MAX_CATEGORIES];

void add_account() {
    num_accounts++;
    accounts[num_accounts - 1].balance = 0;
}

void add_transaction() {
    num_transactions++;
    transactions[num_transactions - 1].id = num_transactions;
    transactions[num_transactions - 1].amount = 0;
}

void add_category() {
    num_categories++;
    categories[num_categories - 1].num_transactions = 0;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("ID: %d, Name: %s, Balance: $%0.2f\n", i, accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("ID: %d, Name: %s, Amount: $%0.2f, Category: %s\n", i, transactions[i].name, transactions[i].amount, transactions[i].category);
    }
}

void print_categories() {
    printf("Categories:\n");
    for (int i = 0; i < num_categories; i++) {
        printf("Name: %s, Number of Transactions: %d\n", categories[i].name, categories[i].num_transactions);
    }
}

int main() {
    add_account();
    add_account();
    add_account();

    add_category();
    add_category();

    add_transaction();
    add_transaction();

    print_accounts();
    print_transactions();
    print_categories();

    return 0;
}