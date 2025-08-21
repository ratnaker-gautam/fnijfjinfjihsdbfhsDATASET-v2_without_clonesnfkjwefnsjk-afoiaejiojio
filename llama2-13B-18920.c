//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ACCOUNTS 100
#define MAX_DEPOSIT 1000
#define MAX_WITHDRAW 500

// Structure to store account information
typedef struct {
    int id;
    int balance;
} account_t;

// Function to initialize the accounts
void init_accounts(account_t *accounts, int num_accounts) {
    int i;
    for (i = 0; i < num_accounts; i++) {
        accounts[i].id = i + 1;
        accounts[i].balance = 0;
    }
}

// Function to deposit money into an account
void deposit(account_t *accounts, int account_id, int amount) {
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].id == account_id) {
            accounts[i].balance += amount;
            break;
        }
    }
}

// Function to withdraw money from an account
void withdraw(account_t *accounts, int account_id, int amount) {
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].id == account_id) {
            if (amount > accounts[i].balance) {
                printf("Insufficient balance\n");
                return;
            }
            accounts[i].balance -= amount;
            break;
        }
    }
}

// Function to check if an account exists
int account_exists(account_t *accounts, int account_id) {
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].id == account_id) {
            return 1;
        }
    }
    return 0;
}

// Function to print the account balances
void print_balances(account_t *accounts) {
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        printf("%d: %d\n", accounts[i].id, accounts[i].balance);
    }
}

int main() {
    account_t accounts[MAX_ACCOUNTS];
    int num_accounts = 0;
    int account_id = 0;

    // Initialize the accounts
    init_accounts(accounts, MAX_ACCOUNTS);

    // Loop until the user quits
    while (1) {
        // Print the current balances
        print_balances(accounts);

        // Ask the user for input
        printf("Enter a command (d/deposit, w/withdraw, q/quit): ");
        char command[10];
        scanf("%9s", command);

        // Handle the user's input
        if (strcmp(command, "d") == 0) {
            // Ask the user for the account ID and amount
            printf("Enter the account ID (1-100): ");
            int account_id;
            scanf("%d", &account_id);
            printf("Enter the amount: ");
            int amount;
            scanf("%d", &amount);

            // Deposit the money
            deposit(accounts, account_id, amount);
        } else if (strcmp(command, "w") == 0) {
            // Ask the user for the account ID and amount
            printf("Enter the account ID (1-100): ");
            int account_id;
            scanf("%d", &account_id);
            printf("Enter the amount: ");
            int amount;
            scanf("%d", &amount);

            // Withdraw the money
            withdraw(accounts, account_id, amount);
        } else if (strcmp(command, "q") == 0) {
            break;
        } else {
            printf("Invalid command\n");
        }
    }

    return 0;
}