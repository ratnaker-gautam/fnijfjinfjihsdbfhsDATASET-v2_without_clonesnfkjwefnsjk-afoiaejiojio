//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_CUSTOMERS 100
#define MAX_BALANCE 100000

// Structure to store customer information
typedef struct {
    char name[50];
    int account_number;
    int balance;
} customer_info;

// Array to store customer information
customer_info customers[MAX_CUSTOMERS];

// Function to deposit money into a customer's account
void deposit(int account_number, int amount) {
    // Check if the account number is valid
    if (account_number < 0 || account_number >= MAX_CUSTOMERS) {
        printf("Invalid account number\n");
        return;
    }

    // Check if the amount is positive
    if (amount < 0) {
        printf("Invalid amount\n");
        return;
    }

    // Increment the balance of the customer
    customers[account_number].balance += amount;

    // Print the updated balance
    printf("Account %d balance updated to %d\n", account_number, customers[account_number].balance);
}

// Function to withdraw money from a customer's account
void withdraw(int account_number, int amount) {
    // Check if the account number is valid
    if (account_number < 0 || account_number >= MAX_CUSTOMERS) {
        printf("Invalid account number\n");
        return;
    }

    // Check if the amount is positive
    if (amount < 0) {
        printf("Invalid amount\n");
        return;
    }

    // Decrement the balance of the customer
    customers[account_number].balance -= amount;

    // Print the updated balance
    printf("Account %d balance updated to %d\n", account_number, customers[account_number].balance);
}

// Function to check the balance of a customer's account
int check_balance(int account_number) {
    // Check if the account number is valid
    if (account_number < 0 || account_number >= MAX_CUSTOMERS) {
        printf("Invalid account number\n");
        return -1;
    }

    return customers[account_number].balance;
}

int main() {
    int account_number, amount;

    // Initialize the customers array with default balances
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].balance = 0;
    }

    // Print the initial balances
    printf("Initial balances:\n");
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        printf("Account %d balance: %d\n", i, customers[i].balance);
    }

    // Loop to handle customer transactions
    while (1) {
        // Print the current balances
        printf("Current balances:\n");
        for (int i = 0; i < MAX_CUSTOMERS; i++) {
            printf("Account %d balance: %d\n", i, customers[i].balance);
        }

        // Ask the user for an account number and amount
        printf("Enter account number (0-%d): ", MAX_CUSTOMERS - 1);
        scanf("%d", &account_number);
        printf("Enter amount (positive only): ");
        scanf("%d", &amount);

        // Check if the account number is valid
        if (account_number < 0 || account_number >= MAX_CUSTOMERS) {
            printf("Invalid account number\n");
            continue;
        }

        // Check if the amount is positive
        if (amount < 0) {
            printf("Invalid amount\n");
            continue;
        }

        // Perform the transaction
        if (amount > 0) {
            deposit(account_number, amount);
        } else {
            withdraw(account_number, amount);
        }
    }

    return 0;
}