//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store bank account information
struct BankAccount {
    int account_number;
    char name[30];
    float balance;
};

// Function to print a bank account
void print_account(struct BankAccount account) {
    printf("Account Number: %d\n", account.account_number);
    printf("Name: %s\n", account.name);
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
void transfer(struct BankAccount *from, struct BankAccount *to, float amount) {
    withdraw(from, amount);
    deposit(to, amount);
}

int main() {
    // Create a bank account
    struct BankAccount account1 = {12345678, "John Doe", 1000.00};

    // Deposit money into the account
    deposit(&account1, 500.00);

    // Withdraw money from the account
    withdraw(&account1, 200.00);

    // Print the account information
    print_account(account1);

    // Create another bank account
    struct BankAccount account2 = {98765432, "Jane Doe", 2000.00};

    // Transfer money between accounts
    transfer(&account1, &account2, 500.00);

    // Print the updated account information
    print_account(account1);
    print_account(account2);

    return 0;
}