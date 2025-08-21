//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of accounts
#define MAX_ACCOUNTS 100

// Define the account structure
typedef struct account {
    int account_number;
    char *name;
    double balance;
} account_t;

// Create an array of accounts
account_t accounts[MAX_ACCOUNTS];

// Initialize the number of accounts to 0
int num_accounts = 0;

// Function to create a new account
void create_account(int account_number, char *name, double balance) {
    // Check if the number of accounts has reached the maximum
    if (num_accounts == MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }

    // Find an empty slot in the accounts array
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].account_number == 0) {
            break;
        }
    }

    // If an empty slot was found, create the new account
    if (i < MAX_ACCOUNTS) {
        accounts[i].account_number = account_number;
        accounts[i].name = strdup(name);
        accounts[i].balance = balance;
        num_accounts++;
    } else {
        printf("Error: No empty slots available.\n");
    }
}

// Function to deposit money into an account
void deposit_money(int account_number, double amount) {
    // Find the account with the given account number
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].account_number == account_number) {
            break;
        }
    }

    // If the account was found, deposit the money
    if (i < MAX_ACCOUNTS) {
        accounts[i].balance += amount;
    } else {
        printf("Error: Account not found.\n");
    }
}

// Function to withdraw money from an account
void withdraw_money(int account_number, double amount) {
    // Find the account with the given account number
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].account_number == account_number) {
            break;
        }
    }

    // If the account was found, withdraw the money
    if (i < MAX_ACCOUNTS) {
        if (accounts[i].balance >= amount) {
            accounts[i].balance -= amount;
        } else {
            printf("Error: Insufficient funds.\n");
        }
    } else {
        printf("Error: Account not found.\n");
    }
}

// Function to print the details of an account
void print_account_details(int account_number) {
    // Find the account with the given account number
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].account_number == account_number) {
            break;
        }
    }

    // If the account was found, print the details
    if (i < MAX_ACCOUNTS) {
        printf("Account Number: %d\n", accounts[i].account_number);
        printf("Name: %s\n", accounts[i].name);
        printf("Balance: %f\n", accounts[i].balance);
    } else {
        printf("Error: Account not found.\n");
    }
}

// Function to print the details of all accounts
void print_all_accounts() {
    // Loop through the array of accounts and print the details of each account
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].account_number != 0) {
            printf("Account Number: %d\n", accounts[i].account_number);
            printf("Name: %s\n", accounts[i].name);
            printf("Balance: %f\n\n", accounts[i].balance);
        }
    }
}

// Main function
int main() {
    // Create some sample accounts
    create_account(12345, "John Doe", 1000.00);
    create_account(54321, "Jane Doe", 2000.00);
    create_account(67890, "Bob Smith", 3000.00);

    // Deposit money into an account
    deposit_money(12345, 500.00);

    // Withdraw money from an account
    withdraw_money(54321, 1000.00);

    // Print the details of an account
    print_account_details(67890);

    // Print the details of all accounts
    print_all_accounts();

    return 0;
}