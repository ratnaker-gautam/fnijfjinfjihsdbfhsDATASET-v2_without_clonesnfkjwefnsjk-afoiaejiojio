//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000

// Account structure
typedef struct {
    int account_number;
    char name[50];
    double balance;
} Account;

// Transaction structure
typedef struct {
    int account_number;
    double amount;
    char type[50];
} Transaction;

// Global variables
Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];
int num_accounts = 0;
int num_transactions = 0;

// Function to create a new account
void create_account(int account_number, char *name, double balance) {
    accounts[num_accounts].account_number = account_number;
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

// Function to deposit money into an account
void deposit_money(int account_number, double amount) {
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            accounts[i].balance += amount;
            break;
        }
    }
}

// Function to withdraw money from an account
void withdraw_money(int account_number, double amount) {
    for (int i = 0; i < num_accounts; i++) {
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

// Function to transfer money between accounts
void transfer_money(int from_account_number, int to_account_number, double amount) {
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == from_account_number) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                for (int j = 0; j < num_accounts; j++) {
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

// Function to print all accounts
void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%d %s %.2f\n", accounts[i].account_number, accounts[i].name, accounts[i].balance);
    }
}

// Function to print all transactions
void print_transactions() {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%d %.2f %s\n", transactions[i].account_number, transactions[i].amount, transactions[i].type);
    }
}

// Main function
int main() {
    // Create some accounts
    create_account(123456, "John Doe", 1000.00);
    create_account(654321, "Jane Smith", 2000.00);
    create_account(789012, "Bill Jones", 3000.00);

    // Deposit some money into an account
    deposit_money(123456, 500.00);

    // Withdraw some money from an account
    withdraw_money(654321, 1000.00);

    // Transfer some money between accounts
    transfer_money(123456, 789012, 200.00);

    // Print all accounts
    print_accounts();

    // Print all transactions
    print_transactions();

    return 0;
}