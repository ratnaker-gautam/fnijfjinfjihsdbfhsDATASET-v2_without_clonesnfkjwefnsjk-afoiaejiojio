//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NAME_LENGTH 50
#define MAX_TRANSACTIONS 100

typedef struct Transaction {
    char name[MAX_NAME_LENGTH];
    double amount;
    struct Transaction *next;
} Transaction;

typedef struct Account {
    double balance;
    int num_transactions;
    Transaction *transactions;
} Account;

Account account;

void init() {
    account.balance = 0.0;
    account.num_transactions = 0;
    account.transactions = NULL;
}

bool add_transaction(const char *name, double amount) {
    Transaction *new_transaction = malloc(sizeof(Transaction));

    if (!new_transaction) {
        return false;
    }

    strncpy(new_transaction->name, name, MAX_NAME_LENGTH);
    new_transaction->amount = amount;
    new_transaction->next = account.transactions;

    account.transactions = new_transaction;
    account.num_transactions++;

    account.balance += amount;

    return true;
}

void display_transactions() {
    Transaction *transaction = account.transactions;

    printf("\nTransactions:\n");
    printf("------------------\n");

    while (transaction != NULL) {
        printf("%s: %.2f\n", transaction->name, transaction->amount);
        transaction = transaction->next;
    }

    printf("------------------\n");
}

int main() {
    init();

    int choice;
    char name[MAX_NAME_LENGTH];
    double amount;

    while (true) {
        printf("\nPersonal Finance Planner\n");
        printf("1. Add Income\n");
        printf("2. Add Expense\n");
        printf("3. Display Transactions\n");
        printf("4. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter income name: ");
                scanf("%s", name);
                printf("Enter income amount: ");
                scanf("%lf", &amount);
                add_transaction(name, amount);
                break;
            case 2:
                printf("Enter expense name: ");
                scanf("%s", name);
                printf("Enter expense amount: ");
                scanf("%lf", &amount);
                add_transaction(name, -amount);
                break;
            case 3:
                display_transactions();
                break;
            case 4:
                free_account();
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

void free_account() {
    Transaction *current, *next;

    current = account.transactions;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }

    account.balance = 0.0;
    account.num_transactions = 0;
}