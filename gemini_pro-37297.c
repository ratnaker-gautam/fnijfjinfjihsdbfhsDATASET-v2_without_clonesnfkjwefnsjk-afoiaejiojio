//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the main data structures
typedef struct account {
    char* name;
    double balance;
    struct transaction* transactions;
} account;

typedef struct transaction {
    char* date;
    char* description;
    double amount;
    struct transaction* next;
} transaction;

// Define the main functions
void add_account(account** accounts, char* name, double balance);
void add_transaction(account** accounts, char* account_name, char* date, char* description, double amount);
void print_accounts(account** accounts);
void free_accounts(account** accounts);

int main() {
    // Initialize the accounts array
    account* accounts[10];
    for (int i = 0; i < 10; i++) {
        accounts[i] = NULL;
    }

    // Add some accounts
    add_account(accounts, "Checking", 1000.00);
    add_account(accounts, "Savings", 2000.00);

    // Add some transactions
    add_transaction(accounts, "Checking", "2023-01-01", "Deposit", 500.00);
    add_transaction(accounts, "Checking", "2023-01-02", "Withdrawal", 200.00);
    add_transaction(accounts, "Savings", "2023-01-03", "Deposit", 1000.00);
    add_transaction(accounts, "Savings", "2023-01-04", "Withdrawal", 500.00);

    // Print the accounts
    print_accounts(accounts);

    // Free the accounts
    free_accounts(accounts);

    return 0;
}

// Define the helper functions
void add_account(account** accounts, char* name, double balance) {
    // Find the first available slot in the accounts array
    int i = 0;
    while (accounts[i] != NULL) {
        i++;
    }

    // Allocate memory for the new account
    accounts[i] = malloc(sizeof(account));

    // Initialize the new account
    accounts[i]->name = strdup(name);
    accounts[i]->balance = balance;
    accounts[i]->transactions = NULL;
}

void add_transaction(account** accounts, char* account_name, char* date, char* description, double amount) {
    // Find the account with the given name
    int i = 0;
    while (accounts[i] != NULL && strcmp(accounts[i]->name, account_name) != 0) {
        i++;
    }

    // If the account was not found, return
    if (accounts[i] == NULL) {
        return;
    }

    // Allocate memory for the new transaction
    transaction* new_transaction = malloc(sizeof(transaction));

    // Initialize the new transaction
    new_transaction->date = strdup(date);
    new_transaction->description = strdup(description);
    new_transaction->amount = amount;
    new_transaction->next = NULL;

    // Add the new transaction to the end of the linked list of transactions
    transaction* current_transaction = accounts[i]->transactions;
    if (current_transaction == NULL) {
        accounts[i]->transactions = new_transaction;
    } else {
        while (current_transaction->next != NULL) {
            current_transaction = current_transaction->next;
        }
        current_transaction->next = new_transaction;
    }
}

void print_accounts(account** accounts) {
    // Loop through the accounts array
    for (int i = 0; i < 10; i++) {
        // If the account is NULL, skip it
        if (accounts[i] == NULL) {
            continue;
        }

        // Print the account name and balance
        printf("%s: $%.2f\n", accounts[i]->name, accounts[i]->balance);

        // Print the transactions for the account
        transaction* current_transaction = accounts[i]->transactions;
        while (current_transaction != NULL) {
            printf("  %s %s $%.2f\n", current_transaction->date, current_transaction->description, current_transaction->amount);
            current_transaction = current_transaction->next;
        }
    }
}

void free_accounts(account** accounts) {
    // Loop through the accounts array
    for (int i = 0; i < 10; i++) {
        // If the account is NULL, skip it
        if (accounts[i] == NULL) {
            continue;
        }

        // Free the account name
        free(accounts[i]->name);

        // Free the linked list of transactions
        transaction* current_transaction = accounts[i]->transactions;
        while (current_transaction != NULL) {
            transaction* next_transaction = current_transaction->next;
            free(current_transaction->date);
            free(current_transaction->description);
            free(current_transaction);
            current_transaction = next_transaction;
        }

        // Free the account itself
        free(accounts[i]);
    }
}