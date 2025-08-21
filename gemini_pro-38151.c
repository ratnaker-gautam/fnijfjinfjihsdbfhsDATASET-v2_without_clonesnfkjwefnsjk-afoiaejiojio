//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of accounts and transactions
#define MAX_ACCOUNTS 1000
#define MAX_TRANSACTIONS 10000

// Define the account structure
typedef struct account {
    int account_number;
    char name[50];
    double balance;
} account;

// Define the transaction structure
typedef struct transaction {
    int account_number;
    char type;
    double amount;
} transaction;

// Declare the array of accounts
account accounts[MAX_ACCOUNTS];

// Declare the array of transactions
transaction transactions[MAX_TRANSACTIONS];

// Initialize the number of accounts and transactions
int num_accounts = 0;
int num_transactions = 0;

// Function to create a new account
void create_account(int account_number, char *name, double balance) {
    // Check if the account number already exists
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            printf("Account number already exists.\n");
            return;
        }
    }

    // Create the new account
    accounts[num_accounts].account_number = account_number;
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;

    // Increment the number of accounts
    num_accounts++;
}

// Function to deposit money into an account
void deposit(int account_number, double amount) {
    // Find the account
    int index = -1;
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            index = i;
            break;
        }
    }

    // Check if the account was found
    if (index == -1) {
        printf("Account not found.\n");
        return;
    }

    // Deposit the money
    accounts[index].balance += amount;
}

// Function to withdraw money from an account
void withdraw(int account_number, double amount) {
    // Find the account
    int index = -1;
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            index = i;
            break;
        }
    }

    // Check if the account was found
    if (index == -1) {
        printf("Account not found.\n");
        return;
    }

    // Check if the withdrawal amount is valid
    if (amount > accounts[index].balance) {
        printf("Insufficient funds.\n");
        return;
    }

    // Withdraw the money
    accounts[index].balance -= amount;
}

// Function to transfer money between accounts
void transfer(int from_account_number, int to_account_number, double amount) {
    // Find the from account
    int from_index = -1;
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == from_account_number) {
            from_index = i;
            break;
        }
    }

    // Check if the from account was found
    if (from_index == -1) {
        printf("From account not found.\n");
        return;
    }

    // Find the to account
    int to_index = -1;
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == to_account_number) {
            to_index = i;
            break;
        }
    }

    // Check if the to account was found
    if (to_index == -1) {
        printf("To account not found.\n");
        return;
    }

    // Check if the transfer amount is valid
    if (amount > accounts[from_index].balance) {
        printf("Insufficient funds.\n");
        return;
    }

    // Transfer the money
    accounts[from_index].balance -= amount;
    accounts[to_index].balance += amount;
}

// Function to print the account statement
void print_statement(int account_number) {
    // Find the account
    int index = -1;
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            index = i;
            break;
        }
    }

    // Check if the account was found
    if (index == -1) {
        printf("Account not found.\n");
        return;
    }

    // Print the account statement
    printf("Account number: %d\n", accounts[index].account_number);
    printf("Name: %s\n", accounts[index].name);
    printf("Balance: $%.2f\n", accounts[index].balance);

    // Print the transactions
    for (int i = 0; i < num_transactions; i++) {
        if (transactions[i].account_number == account_number) {
            printf("%c $%.2f\n", transactions[i].type, transactions[i].amount);
        }
    }
}

// Main function
int main() {
    // Create some accounts
    create_account(12345, "John Doe", 1000.00);
    create_account(54321, "Jane Smith", 2000.00);

    // Deposit some money into the accounts
    deposit(12345, 500.00);
    deposit(54321, 1000.00);

    // Withdraw some money from the accounts
    withdraw(12345, 300.00);
    withdraw(54321, 500.00);

    // Transfer some money between the accounts
    transfer(12345, 54321, 200.00);

    // Print the account statements
    print_statement(12345);
    print_statement(54321);

    return 0;
}