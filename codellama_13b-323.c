//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: mathematical
/*
 * A Banking Record System in a Mathematical Style
 *
 * This program stores the balance of a bank account and allows the user to perform various
 * operations on it, such as depositing and withdrawing money, checking the balance, and
 * calculating the interest earned.
 */

#include <stdio.h>
#include <stdlib.h>

// Structure to store the bank account information
typedef struct {
    float balance;
    float interest;
} Account;

// Function to initialize the bank account
void initAccount(Account *account) {
    account->balance = 0.0f;
    account->interest = 0.0f;
}

// Function to deposit money into the bank account
void deposit(Account *account, float amount) {
    account->balance += amount;
}

// Function to withdraw money from the bank account
void withdraw(Account *account, float amount) {
    if (account->balance >= amount) {
        account->balance -= amount;
    } else {
        printf("Insufficient balance\n");
    }
}

// Function to calculate the interest earned on the bank account
void calculateInterest(Account *account) {
    account->interest = account->balance * 0.01;
}

// Function to print the bank account information
void printAccount(Account *account) {
    printf("Balance: $%.2f\n", account->balance);
    printf("Interest: $%.2f\n", account->interest);
}

int main() {
    // Create a new bank account
    Account account;
    initAccount(&account);

    // Deposit $1000 into the bank account
    deposit(&account, 1000.0f);

    // Withdraw $500 from the bank account
    withdraw(&account, 500.0f);

    // Calculate the interest earned on the bank account
    calculateInterest(&account);

    // Print the bank account information
    printAccount(&account);

    return 0;
}