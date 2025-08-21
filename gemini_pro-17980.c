//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of accounts
#define MAX_ACCOUNTS 100

// Define the account structure
typedef struct {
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
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }

    // Create a new account
    accounts[num_accounts].account_number = account_number;
    accounts[num_accounts].name = name;
    accounts[num_accounts].balance = balance;

    // Increment the number of accounts
    num_accounts++;
}

// Function to deposit money into an account
void deposit_money(int account_number, double amount) {
    // Find the account by account number
    int index = -1;
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            index = i;
            break;
        }
    }

    // Check if the account was found
    if (index == -1) {
        printf("Error: Account not found.\n");
        return;
    }

    // Deposit the money into the account
    accounts[index].balance += amount;
}

// Function to withdraw money from an account
void withdraw_money(int account_number, double amount) {
    // Find the account by account number
    int index = -1;
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            index = i;
            break;
        }
    }

    // Check if the account was found
    if (index == -1) {
        printf("Error: Account not found.\n");
        return;
    }

    // Withdraw the money from the account
    accounts[index].balance -= amount;
}

// Function to print the account details
void print_account(int account_number) {
    // Find the account by account number
    int index = -1;
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            index = i;
            break;
        }
    }

    // Check if the account was found
    if (index == -1) {
        printf("Error: Account not found.\n");
        return;
    }

    // Print the account details
    printf("Account Number: %d\n", accounts[index].account_number);
    printf("Name: %s\n", accounts[index].name);
    printf("Balance: %f\n", accounts[index].balance);
}

// Function to print all the accounts
void print_all_accounts() {
    for (int i = 0; i < num_accounts; i++) {
        printf("Account Number: %d\n", accounts[i].account_number);
        printf("Name: %s\n", accounts[i].name);
        printf("Balance: %f\n\n", accounts[i].balance);
    }
}

// Main function
int main() {
    // Create a new account
    create_account(123456, "John Doe", 1000.00);

    // Deposit money into the account
    deposit_money(123456, 500.00);

    // Withdraw money from the account
    withdraw_money(123456, 300.00);

    // Print the account details
    print_account(123456);

    // Print all the accounts
    print_all_accounts();

    return 0;
}