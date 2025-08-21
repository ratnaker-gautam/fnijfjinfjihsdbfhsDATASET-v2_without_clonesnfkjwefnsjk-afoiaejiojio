//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Define the account types
#define CHECKING 1
#define SAVINGS 2
#define CREDIT 3

// Define the transaction types
#define DEPOSIT 1
#define WITHDRAWAL 2

// Define the maximum number of accounts and transactions
#define MAX_ACCOUNTS 5
#define MAX_TRANSACTIONS 100

// Define the account struct
typedef struct {
    int type;
    double balance;
    char name[50];
} account;

// Define the transaction struct
typedef struct {
    int type;
    double amount;
    char description[50];
} transaction;

// Create an array of accounts
account accounts[MAX_ACCOUNTS];

// Create an array of transactions
transaction transactions[MAX_TRANSACTIONS];

// Initialize the number of accounts and transactions
int num_accounts = 0;
int num_transactions = 0;

// Function to add an account
void add_account(int type, double balance, char *name) {
    // Check if the number of accounts has reached the maximum
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }

    // Add the account to the array
    accounts[num_accounts].type = type;
    accounts[num_accounts].balance = balance;
    strcpy(accounts[num_accounts].name, name);

    // Increment the number of accounts
    num_accounts++;
}

// Function to add a transaction
void add_transaction(int type, double amount, char *description) {
    // Check if the number of transactions has reached the maximum
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }

    // Add the transaction to the array
    transactions[num_transactions].type = type;
    transactions[num_transactions].amount = amount;
    strcpy(transactions[num_transactions].description, description);

    // Increment the number of transactions
    num_transactions++;
}

// Function to print the accounts
void print_accounts() {
    // Loop through the accounts
    for (int i = 0; i < num_accounts; i++) {
        // Print the account information
        printf("Account %d:\n", i + 1);
        printf("Type: %s\n", accounts[i].type == CHECKING ? "Checking" : accounts[i].type == SAVINGS ? "Savings" : "Credit");
        printf("Balance: $%.2f\n", accounts[i].balance);
        printf("Name: %s\n\n", accounts[i].name);
    }
}

// Function to print the transactions
void print_transactions() {
    // Loop through the transactions
    for (int i = 0; i < num_transactions; i++) {
        // Print the transaction information
        printf("Transaction %d:\n", i + 1);
        printf("Type: %s\n", transactions[i].type == DEPOSIT ? "Deposit" : "Withdrawal");
        printf("Amount: $%.2f\n", transactions[i].amount);
        printf("Description: %s\n\n", transactions[i].description);
    }
}

// Main function
int main() {
    // Add some accounts
    add_account(CHECKING, 1000.00, "Checking Account");
    add_account(SAVINGS, 2000.00, "Savings Account");
    add_account(CREDIT, 3000.00, "Credit Card");

    // Add some transactions
    add_transaction(DEPOSIT, 500.00, "Deposit into Checking Account");
    add_transaction(WITHDRAWAL, 200.00, "Withdrawal from Savings Account");
    add_transaction(DEPOSIT, 100.00, "Deposit into Credit Card");

    // Print the accounts
    print_accounts();

    // Print the transactions
    print_transactions();

    return 0;
}