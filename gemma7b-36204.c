//Gemma-7B DATASET v1.0 Category: Personal Finance Planner ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>

// Define a macro for formatting currency
#define CURRENCY_FORMAT "%0.2lf"

// Define a structure to represent a financial account
typedef struct Account {
    char name[20];
    double balance;
    double interest_rate;
} Account;

// Function to calculate the interest on an account
double calculate_interest(Account account, double years) {
    double interest = account.balance * account.interest_rate * years;
    return interest;
}

// Function to withdraw money from an account
void withdraw(Account *account, double amount) {
    if (amount <= account->balance) {
        account->balance -= amount;
    } else {
        printf("Error: Insufficient funds.\n");
    }
}

// Function to deposit money into an account
void deposit(Account *account, double amount) {
    account->balance += amount;
}

int main() {
    // Create an account
    Account account;
    strcpy(account.name, "John Doe");
    account.balance = 1000.0;
    account.interest_rate = 2.5;

    // Calculate the interest on the account
    double interest = calculate_interest(account, 5);
    printf("Interest: %lf\n", interest);

    // Withdraw money from the account
    withdraw(&account, 200.0);
    printf("Balance: %lf\n", account.balance);

    // Deposit money into the account
    deposit(&account, 150.0);
    printf("Balance: %lf\n", account.balance);

    return 0;
}