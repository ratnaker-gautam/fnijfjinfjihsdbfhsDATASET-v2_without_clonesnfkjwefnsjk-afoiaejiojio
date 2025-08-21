//Falcon2-11B DATASET v1.0 Category: Personal Finance Planner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define MAX_AMOUNT 1000000
#define MAX_BALANCE 1000000

// This is a simple recursive function to add two numbers
int add(int a, int b) {
    return a + b;
}

// This function simulates adding a new income to the user's account
void addIncome(int accountBalance, int income) {
    // If the account balance is already at its limit, return without doing anything
    if (accountBalance >= MAX_BALANCE) {
        return;
    } else {
        // Add the income to the account balance
        accountBalance += income;
        // Call the same function recursively with the updated balance
        addIncome(accountBalance, income);
    }
}

// This function simulates withdrawing money from the user's account
void withdraw(int accountBalance, int amount) {
    // If the account balance is less than the withdrawal amount, return without doing anything
    if (accountBalance < amount) {
        return;
    } else {
        // Subtract the withdrawal amount from the account balance
        accountBalance -= amount;
        // Call the same function recursively with the updated balance
        withdraw(accountBalance, amount);
    }
}

int main() {
    // Initialize the user's account balance to 0
    int accountBalance = 0;
    // Add a fixed income of $5000 to the user's account balance
    addIncome(accountBalance, 5000);
    // Print the user's account balance
    printf("Account Balance: %d\n", accountBalance);
    // Add a variable income of $100 to the user's account balance
    addIncome(accountBalance, 100);
    // Print the user's account balance
    printf("Account Balance: %d\n", accountBalance);
    // Add a variable income of $500 to the user's account balance
    addIncome(accountBalance, 500);
    // Print the user's account balance
    printf("Account Balance: %d\n", accountBalance);
    // Add a variable income of $1000 to the user's account balance
    addIncome(accountBalance, 1000);
    // Print the user's account balance
    printf("Account Balance: %d\n", accountBalance);
    // Withdraw $200 from the user's account balance
    withdraw(accountBalance, 200);
    // Print the user's account balance
    printf("Account Balance: %d\n", accountBalance);
    // Withdraw $300 from the user's account balance
    withdraw(accountBalance, 300);
    // Print the user's account balance
    printf("Account Balance: %d\n", accountBalance);
    // Withdraw $400 from the user's account balance
    withdraw(accountBalance, 400);
    // Print the user's account balance
    printf("Account Balance: %d\n", accountBalance);
    // Withdraw $500 from the user's account balance
    withdraw(accountBalance, 500);
    // Print the user's account balance
    printf("Account Balance: %d\n", accountBalance);
    return 0;
}