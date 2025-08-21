//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_CATEGORIES 10
#define MAX_TRANSACTIONS 50

typedef struct {
    char name[50];
    float amount;
    char category[MAX_CATEGORIES][30];
    int category_count;
} Transaction;

void init_transaction(Transaction *transaction, const char *name, float amount, const char *category) {
    strcpy(transaction->name, name);
    transaction->amount = amount;
    transaction->category_count = 0;

    if (transaction->category_count >= MAX_CATEGORIES) {
        printf("Error: Maximum number of categories reached.\n");
        exit(EXIT_FAILURE);
    }

    strcpy(transaction->category[transaction->category_count], category);
    transaction->category_count++;
}

void print_transaction(const Transaction *transaction) {
    printf("%s: %.2f %s\n", transaction->name, transaction->amount, transaction->category[0]);

    for (int i = 1; i < transaction->category_count; i++) {
        printf("   %s\n", transaction->category[i]);
    }
}

void add_transaction(Transaction transactions[], int *num_transactions, const char *name, float amount, const char *category) {
    Transaction new_transaction;

    init_transaction(&new_transaction, name, amount, category);

    transactions[*num_transactions] = new_transaction;
    (*num_transactions)++;
}

void print_transactions(const Transaction transactions[], int num_transactions) {
    printf("\nTransactions:\n");

    for (int i = 0; i < num_transactions; i++) {
        print_transaction(&transactions[i]);
    }
}

int main() {
    Transaction transactions[MAX_TRANSACTIONS] = {0};
    int num_transactions = 0;

    add_transaction(transactions, &num_transactions, "Groceries", 50.0, "Fruits");
    add_transaction(transactions, &num_transactions, "Groceries", 30.0, "Vegetables");
    add_transaction(transactions, &num_transactions, "Gasoline", 35.0, "");
    add_transaction(transactions, &num_transactions, "Rent", 1000.0, "Housing");

    print_transactions(transactions, num_transactions);

    return EXIT_SUCCESS;
}