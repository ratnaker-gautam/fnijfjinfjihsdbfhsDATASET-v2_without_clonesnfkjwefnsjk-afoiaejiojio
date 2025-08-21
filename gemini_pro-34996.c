//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A surrealist personal finance planner

// Define some constants
#define NUM_ACCOUNTS 5
#define NUM_TRANSACTIONS 10

// Define some structs
typedef struct {
    char *name;
    double balance;
} account;

typedef struct {
    account *from;
    account *to;
    double amount;
} transaction;

// Define some global variables
account accounts[NUM_ACCOUNTS];
transaction transactions[NUM_TRANSACTIONS];

// Initialize the global variables
void init() {
    // Initialize the accounts
    for (int i = 0; i < NUM_ACCOUNTS; i++) {
        accounts[i].name = malloc(10);
        sprintf(accounts[i].name, "Account %d", i);
        accounts[i].balance = rand() % 1000;
    }

    // Initialize the transactions
    for (int i = 0; i < NUM_TRANSACTIONS; i++) {
        transactions[i].from = &accounts[rand() % NUM_ACCOUNTS];
        transactions[i].to = &accounts[rand() % NUM_ACCOUNTS];
        transactions[i].amount = rand() % 100;
    }
}

// Print the current state of the accounts
void print_accounts() {
    for (int i = 0; i < NUM_ACCOUNTS; i++) {
        printf("%s: %f\n", accounts[i].name, accounts[i].balance);
    }
}

// Execute a transaction
void execute_transaction(transaction *t) {
    t->from->balance -= t->amount;
    t->to->balance += t->amount;
}

// Main function
int main() {
    // Initialize the global variables
    init();

    // Print the initial state of the accounts
    print_accounts();

    // Execute the transactions
    for (int i = 0; i < NUM_TRANSACTIONS; i++) {
        execute_transaction(&transactions[i]);
    }

    // Print the final state of the accounts
    print_accounts();

    return 0;
}