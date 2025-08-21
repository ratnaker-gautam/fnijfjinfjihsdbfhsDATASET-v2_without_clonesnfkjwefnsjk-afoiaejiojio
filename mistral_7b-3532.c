//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 50
#define MAX_TRANSACTIONS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    float balance;
} Account;

typedef struct {
    char category[MAX_NAME_LENGTH];
    Account account;
} Category;

typedef struct Transaction {
    int id;
    char description[MAX_DESCRIPTION_LENGTH];
    float amount;
    Category *category;
} Transaction;

Category categories[MAX_CATEGORIES];
Transaction transactions[MAX_TRANSACTIONS];
int num_categories = 0, num_transactions = 0;

void init_category(Category *category, const char *name) {
    strcpy(category->category, name);
    category->account.balance = 0.0;
}

void add_transaction(Transaction *transaction, const char *description, float amount, Category *category) {
    strcpy(transaction->description, description);
    transaction->amount = amount;
    transaction->category = category;
    transaction->id = num_transactions++;

    category->account.balance += amount;
}

void print_transaction(const Transaction *transaction) {
    printf("%d: %s %s %+.2f\n", transaction->id, transaction->category->category, transaction->description, transaction->amount);
}

void print_category(const Category *category) {
    printf("\n%s:\n", category->category);
    printf("Balance: %+.2f\n", category->account.balance);

    for (int i = 0; i < num_transactions; ++i) {
        if (transactions[i].category == category) {
            print_transaction(&transactions[i]);
        }
    }
}

void print_all_categories() {
    for (int i = 0; i < num_categories; ++i) {
        print_category(&categories[i]);
    }
}

int main() {
    // Initialize categories
    init_category(&categories[0], "Food");
    init_category(&categories[1], "Rent");
    init_category(&categories[2], "Utilities");

    // Add transactions
    add_transaction(&transactions[0], "Groceries", 50.0, &categories[0]);
    add_transaction(&transactions[1], "Dinner out", -50.0, &categories[0]);
    add_transaction(&transactions[2], "Gas bill", 100.0, &categories[2]);

    // Print all transactions and categories
    print_all_categories();

    return 0;
}