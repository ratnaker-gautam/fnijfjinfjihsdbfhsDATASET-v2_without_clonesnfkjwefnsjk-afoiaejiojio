//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of accounts and transactions
#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100

// Define the account structure
typedef struct {
    char name[50];
    char type[50];
    double balance;
} Account;

// Define the transaction structure
typedef struct {
    char date[11];
    char description[100];
    double amount;
} Transaction;

// Define the global variables
Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];
int num_accounts = 0;
int num_transactions = 0;

// Function to create a new account
void create_account(char *name, char *type, double balance) {
    // Check if the maximum number of accounts has been reached
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }

    // Create a new account
    Account account;
    strcpy(account.name, name);
    strcpy(account.type, type);
    account.balance = balance;

    // Add the account to the array of accounts
    accounts[num_accounts] = account;
    num_accounts++;
}

// Function to create a new transaction
void create_transaction(char *date, char *description, double amount) {
    // Check if the maximum number of transactions has been reached
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }

    // Create a new transaction
    Transaction transaction;
    strcpy(transaction.date, date);
    strcpy(transaction.description, description);
    transaction.amount = amount;

    // Add the transaction to the array of transactions
    transactions[num_transactions] = transaction;
    num_transactions++;
}

// Function to print the account balances
void print_balances() {
    // Loop through the accounts and print the balances
    for (int i = 0; i < num_accounts; i++) {
        printf("%s: %.2f\n", accounts[i].name, accounts[i].balance);
    }
}

// Function to print the transactions
void print_transactions() {
    // Loop through the transactions and print the details
    for (int i = 0; i < num_transactions; i++) {
        printf("%s: %s: %.2f\n", transactions[i].date, transactions[i].description, transactions[i].amount);
    }
}

// Function to get the user's input
void get_input() {
    // Get the user's input
    char input[100];
    printf("> ");
    fgets(input, 100, stdin);

    // Parse the user's input
    char *command = strtok(input, " ");
    char *args[10];
    int num_args = 0;
    while (args[num_args] = strtok(NULL, " ")) {
        num_args++;
    }

    // Execute the command
    if (strcmp(command, "create_account") == 0) {
        if (num_args < 3) {
            printf("Error: Invalid number of arguments.\n");
            return;
        }

        create_account(args[0], args[1], atof(args[2]));
    } else if (strcmp(command, "create_transaction") == 0) {
        if (num_args < 3) {
            printf("Error: Invalid number of arguments.\n");
            return;
        }

        create_transaction(args[0], args[1], atof(args[2]));
    } else if (strcmp(command, "print_balances") == 0) {
        print_balances();
    } else if (strcmp(command, "print_transactions") == 0) {
        print_transactions();
    } else if (strcmp(command, "exit") == 0) {
        exit(0);
    } else {
        printf("Error: Invalid command.\n");
    }
}

// Main function
int main() {
    // Create a few sample accounts and transactions
    create_account("Checking", "Checking", 1000.00);
    create_account("Savings", "Savings", 2000.00);
    create_transaction("2023-01-01", "Deposit", 500.00);
    create_transaction("2023-01-02", "Withdrawal", 200.00);

    // Get the user's input
    while (1) {
        get_input();
    }

    return 0;
}