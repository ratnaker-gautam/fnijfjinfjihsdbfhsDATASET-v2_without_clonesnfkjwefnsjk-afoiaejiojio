//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ACCOUNT_NAME_LENGTH 20
#define MAX_PASSWORD_LENGTH 10
#define MIN_BALANCE 100
#define MAX_BALANCE 10000

// Structure to store account information
typedef struct {
    char name[MAX_ACCOUNT_NAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    int balance;
} account_t;

// Function to create a new account
void create_account(account_t *account) {
    // Generate a random password
    srand(time(NULL));
    account->password[0] = '0' + (rand() % 9);
    account->password[1] = '0' + (rand() % 9);
    account->password[2] = '\0';

    // Set the initial balance to the minimum balance
    account->balance = MIN_BALANCE;

    // Print the account information
    printf("New account created for %s with password %s and initial balance %d\n",
           account->name, account->password, account->balance);
}

// Function to deposit money into an account
void deposit(account_t *account, int amount) {
    // Check if the amount is positive and within the allowed range
    if (amount > 0 && amount <= MAX_BALANCE) {
        account->balance += amount;
        printf("Deposited %d into account %s, new balance is %d\n",
               amount, account->name, account->balance);
    } else {
        printf("Invalid amount, must be positive and within the range of [%d, %d]\n",
               MIN_BALANCE, MAX_BALANCE);
    }
}

// Function to withdraw money from an account
void withdraw(account_t *account, int amount) {
    // Check if the amount is positive and within the allowed range
    if (amount > 0 && amount <= account->balance) {
        account->balance -= amount;
        printf("Withdrew %d from account %s, new balance is %d\n",
               amount, account->name, account->balance);
    } else {
        printf("Invalid amount, must be positive and within the range of [%d, %d]\n",
               MIN_BALANCE, MAX_BALANCE);
    }
}

// Function to check the account balance
void check_balance(account_t *account) {
    printf("Account balance for %s is %d\n",
           account->name, account->balance);
}

int main() {
    // Create a new account
    account_t account;
    create_account(&account);

    // Deposit some money
    deposit(&account, 500);

    // Withdraw some money
    withdraw(&account, 300);

    // Check the account balance
    check_balance(&account);

    return 0;
}