//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct to represent a bank account
struct BankAccount {
    int accountNumber;
    int balance;
    char name[100];
};

// Function to print the bank account information
void printBankAccount(struct BankAccount *account) {
    printf("Account Number: %d\n", account->accountNumber);
    printf("Balance: %d\n", account->balance);
    printf("Name: %s\n", account->name);
}

// Function to deposit money into the bank account
void deposit(struct BankAccount *account, int amount) {
    account->balance += amount;
}

// Function to withdraw money from the bank account
void withdraw(struct BankAccount *account, int amount) {
    account->balance -= amount;
}

int main() {
    // Create a bank account
    struct BankAccount account;
    account.accountNumber = 123456;
    account.balance = 1000;
    strcpy(account.name, "John Doe");

    // Print the bank account information
    printBankAccount(&account);

    // Deposit $500
    deposit(&account, 500);
    printf("Deposit $500\n");
    printBankAccount(&account);

    // Withdraw $200
    withdraw(&account, 200);
    printf("Withdraw $200\n");
    printBankAccount(&account);

    return 0;
}