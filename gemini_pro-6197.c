//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 1000
#define MAX_TRANSACTIONS 10000

// Account struct
typedef struct Account {
    char name[50];
    int account_number;
    double balance;
} Account;

// Transaction struct
typedef struct Transaction {
    int account_number;
    double amount;
    char type[50];
} Transaction;

// Array of accounts
Account accounts[MAX_ACCOUNTS];

// Array of transactions
Transaction transactions[MAX_TRANSACTIONS];

// Initialize the banking record system
void init() {
    memset(accounts, 0, sizeof(accounts));
    memset(transactions, 0, sizeof(transactions));
}

// Create a new account
void create_account(int account_number, char *name, double balance) {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].account_number == 0) {
            accounts[i].account_number = account_number;
            strcpy(accounts[i].name, name);
            accounts[i].balance = balance;
            break;
        }
    }
}

// Deposit money into an account
void deposit(int account_number, double amount) {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].account_number == account_number) {
            accounts[i].balance += amount;
            break;
        }
    }
}

// Withdraw money from an account
void withdraw(int account_number, double amount) {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].account_number == account_number) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
            } else {
                printf("Insufficient funds\n");
            }
            break;
        }
    }
}

// Transfer money between accounts
void transfer(int from_account_number, int to_account_number, double amount) {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].account_number == from_account_number) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                for (int j = 0; j < MAX_ACCOUNTS; j++) {
                    if (accounts[j].account_number == to_account_number) {
                        accounts[j].balance += amount;
                        break;
                    }
                }
            } else {
                printf("Insufficient funds\n");
            }
            break;
        }
    }
}

// Get the balance of an account
double get_balance(int account_number) {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].account_number == account_number) {
            return accounts[i].balance;
        }
    }
    return 0;
}

// Print the account statement
void print_statement(int account_number) {
    printf("Account Statement\n");
    printf("-----------------------------\n");
    printf("Account Number: %d\n", account_number);
    printf("Name: %s\n", accounts[account_number].name);
    printf("Balance: %f\n", accounts[account_number].balance);
    printf("\n");
    printf("Transactions:\n");
    printf("-----------------------------\n");
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        if (transactions[i].account_number == account_number) {
            printf("%s %f\n", transactions[i].type, transactions[i].amount);
        }
    }
    printf("\n");
}

// Main function
int main() {
    // Initialize the banking record system
    init();

    // Create some accounts
    create_account(123456, "John Doe", 1000.00);
    create_account(654321, "Jane Doe", 2000.00);

    // Deposit money into an account
    deposit(123456, 500.00);

    // Withdraw money from an account
    withdraw(654321, 300.00);

    // Transfer money between accounts
    transfer(123456, 654321, 200.00);

    // Get the balance of an account
    printf("Balance of account 123456: %f\n", get_balance(123456));

    // Print the account statement
    print_statement(654321);

    return 0;
}