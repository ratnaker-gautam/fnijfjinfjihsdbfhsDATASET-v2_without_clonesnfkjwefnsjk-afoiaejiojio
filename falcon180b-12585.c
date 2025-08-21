//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of accounts that can be created
#define MAX_ACCOUNTS 100

// Define the structure for each account
typedef struct {
    int account_number;
    char name[50];
    float balance;
    bool is_active;
} Account;

// Define the global array of accounts
Account accounts[MAX_ACCOUNTS];

// Define the number of accounts currently in use
int num_accounts = 0;

// Function to create a new account
void create_account(int account_number, char* name, float balance) {
    // Check if there are any available slots for a new account
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }

    // Find the next available slot for the new account
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (!accounts[i].is_active) {
            break;
        }
    }

    // Initialize the new account
    accounts[i].account_number = account_number;
    strcpy(accounts[i].name, name);
    accounts[i].balance = balance;
    accounts[i].is_active = true;

    // Increment the number of accounts
    num_accounts++;

    printf("Account created successfully.\n");
}

// Function to deposit money into an account
void deposit(int account_number, float amount) {
    // Check if the account exists
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].account_number == account_number && accounts[i].is_active) {
            break;
        }
    }
    if (i == MAX_ACCOUNTS) {
        printf("Error: Account not found.\n");
        return;
    }

    // Deposit the money into the account
    accounts[i].balance += amount;

    printf("Deposit successful.\n");
}

// Function to withdraw money from an account
void withdraw(int account_number, float amount) {
    // Check if the account exists
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].account_number == account_number && accounts[i].is_active) {
            break;
        }
    }
    if (i == MAX_ACCOUNTS) {
        printf("Error: Account not found.\n");
        return;
    }

    // Check if the account has enough balance for the withdrawal
    if (accounts[i].balance < amount) {
        printf("Error: Insufficient balance.\n");
        return;
    }

    // Withdraw the money from the account
    accounts[i].balance -= amount;

    printf("Withdrawal successful.\n");
}

// Function to check the balance of an account
void check_balance(int account_number) {
    // Check if the account exists
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].account_number == account_number && accounts[i].is_active) {
            break;
        }
    }
    if (i == MAX_ACCOUNTS) {
        printf("Error: Account not found.\n");
        return;
    }

    // Print the balance of the account
    printf("Current balance: $%.2f\n", accounts[i].balance);
}

// Main function
int main() {
    // Example usage of the functions
    create_account(12345, "John Doe", 1000.00);
    deposit(12345, 500.00);
    withdraw(12345, 200.00);
    check_balance(12345);

    return 0;
}