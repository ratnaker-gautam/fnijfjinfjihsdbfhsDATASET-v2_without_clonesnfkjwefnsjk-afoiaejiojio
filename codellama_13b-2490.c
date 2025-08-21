//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: introspective
// Banking Record System Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Structure to represent a bank account
struct BankAccount {
    char name[50];
    char account_number[10];
    float balance;
};

// Function to create a new bank account
struct BankAccount create_account(char *name, char *account_number, float balance) {
    struct BankAccount account;
    strcpy(account.name, name);
    strcpy(account.account_number, account_number);
    account.balance = balance;
    return account;
}

// Function to display a bank account
void display_account(struct BankAccount account) {
    printf("Name: %s\n", account.name);
    printf("Account Number: %s\n", account.account_number);
    printf("Balance: %.2f\n", account.balance);
}

// Function to deposit money into a bank account
void deposit(struct BankAccount *account, float amount) {
    account->balance += amount;
}

// Function to withdraw money from a bank account
void withdraw(struct BankAccount *account, float amount) {
    account->balance -= amount;
}

// Function to transfer money between bank accounts
void transfer(struct BankAccount *from_account, struct BankAccount *to_account, float amount) {
    withdraw(from_account, amount);
    deposit(to_account, amount);
}

int main() {
    // Create two bank accounts
    struct BankAccount account1 = create_account("John Doe", "123456789", 500.00);
    struct BankAccount account2 = create_account("Jane Doe", "987654321", 1000.00);

    // Display the balance of each account
    display_account(account1);
    display_account(account2);

    // Deposit $100 into account1
    deposit(&account1, 100.00);
    display_account(account1);

    // Withdraw $50 from account2
    withdraw(&account2, 50.00);
    display_account(account2);

    // Transfer $100 from account1 to account2
    transfer(&account1, &account2, 100.00);
    display_account(account1);
    display_account(account2);

    return 0;
}