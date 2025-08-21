//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_ACCOUNTS 100
#define MAX_BALANCE 10000

// Structure to store account information
typedef struct {
    char name[50];
    int balance;
} account_t;

// Global variable to store the list of accounts
account_t accounts[MAX_ACCOUNTS];

// Function to create a new account
void create_account(char *name, int balance) {
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (strcmp(accounts[i].name, name) != 0) {
            break;
        }
    }
    if (i == MAX_ACCOUNTS) {
        printf("Sorry, maximum number of accounts reached\n");
        return;
    }
    strcpy(accounts[i].name, name);
    accounts[i].balance = balance;
}

// Function to deposit money into an account
void deposit(int account_no, int amount) {
    if (account_no >= 0 && account_no < MAX_ACCOUNTS) {
        accounts[account_no].balance += amount;
        printf("Account %d balance updated to %d\n", account_no, accounts[account_no].balance);
    } else {
        printf("Invalid account number\n");
    }
}

// Function to withdraw money from an account
void withdraw(int account_no, int amount) {
    if (account_no >= 0 && account_no < MAX_ACCOUNTS) {
        if (amount > accounts[account_no].balance) {
            printf("Insufficient balance\n");
            return;
        }
        accounts[account_no].balance -= amount;
        printf("Account %d balance updated to %d\n", account_no, accounts[account_no].balance);
    } else {
        printf("Invalid account number\n");
    }
}

// Function to transfer money from one account to another
void transfer(int from_account_no, int to_account_no, int amount) {
    if (from_account_no >= 0 && from_account_no < MAX_ACCOUNTS &&
            to_account_no >= 0 && to_account_no < MAX_ACCOUNTS) {
        if (amount > accounts[from_account_no].balance) {
            printf("Insufficient balance in account %d\n", from_account_no);
            return;
        }
        accounts[from_account_no].balance -= amount;
        accounts[to_account_no].balance += amount;
        printf("Amount transferred from account %d to account %d\n", from_account_no, to_account_no);
    } else {
        printf("Invalid account numbers\n");
    }
}

int main() {
    int account_no, amount;
    char name[50];

    // Create some accounts
    create_account("John Doe", 1000);
    create_account("Jane Doe", 500);
    create_account("Bob Smith", 2000);

    // Perform some transactions
    deposit(0, 500);
    deposit(1, 1000);
    withdraw(0, 300);
    transfer(0, 1, 200);

    return 0;
}