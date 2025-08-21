//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

// Define a struct to hold financial information
typedef struct {
    char name[50];
    float balance;
    float income;
    float expenses;
} account;

// Function to create a new account
void create_account(account* acc, char* name) {
    strcpy(acc->name, name);
    acc->balance = 0;
    acc->income = 0;
    acc->expenses = 0;
}

// Function to deposit money into an account
void deposit(account* acc, float amount) {
    acc->balance += amount;
    acc->income += amount;
}

// Function to withdraw money from an account
void withdraw(account* acc, float amount) {
    if (acc->balance >= amount) {
        acc->balance -= amount;
        acc->expenses += amount;
    } else {
        printf("Insufficient funds.\n");
    }
}

// Function to display account information
void display_account(account acc) {
    printf("Name: %s\n", acc.name);
    printf("Balance: $%.2f\n", acc.balance);
    printf("Income: $%.2f\n", acc.income);
    printf("Expenses: $%.2f\n", acc.expenses);
}

// Main function
int main() {
    account my_account;
    create_account(&my_account, "My Account");

    deposit(&my_account, 1000);
    withdraw(&my_account, 500);

    display_account(my_account);

    return 0;
}