//Gemma-7B DATASET v1.0 Category: Personal Finance Planner ; Style: retro
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of accounts
#define MAX_ACCOUNTS 10

// Define the account structure
typedef struct Account {
    char name[20];
    int account_number;
    double balance;
} Account;

// Create an array of accounts
Account accounts[MAX_ACCOUNTS];

// Function to add an account
void add_account(char name[], int account_number, double balance) {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].account_number == 0) {
            accounts[i].account_number = account_number;
            strcpy(accounts[i].name, name);
            accounts[i].balance = balance;
            return;
        }
    }

    // If all accounts are full, print an error message
    printf("Error: The maximum number of accounts has been reached.\n");
}

// Function to withdraw money from an account
void withdraw(int account_number, double amount) {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].account_number == account_number) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                printf("Withdrawal successful.\n");
            } else {
                printf("Error: Insufficient funds.\n");
            }
            return;
        }
    }

    // If the account number is not found, print an error message
    printf("Error: Account number not found.\n");
}

// Function to transfer money between accounts
void transfer(int account_number_from, int account_number_to, double amount) {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].account_number == account_number_from) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                for (int j = 0; j < MAX_ACCOUNTS; j++) {
                    if (accounts[j].account_number == account_number_to) {
                        accounts[j].balance += amount;
                        printf("Transfer successful.\n");
                    }
                }
            } else {
                printf("Error: Insufficient funds.\n");
            }
            return;
        }
    }

    // If the account numbers are not found, print an error message
    printf("Error: Account numbers not found.\n");
}

int main() {
    // Add some accounts
    add_account("John Doe", 123456, 1000.0);
    add_account("Jane Doe", 654321, 2000.0);
    add_account("Bill Smith", 341268, 3000.0);

    // Withdraw money from an account
    withdraw(123456, 500.0);

    // Transfer money between accounts
    transfer(654321, 341268, 200.0);

    // Print the accounts
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        printf("Account name: %s, Account number: %d, Balance: %.2lf\n", accounts[i].name, accounts[i].account_number, accounts[i].balance);
    }

    return 0;
}