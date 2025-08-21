//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: modular
/*
 * Banking Record System
 *
 * A modular example program that demonstrates the use of functions,
 * structs, and pointers in C.
 *
 * Author: [Your Name]
 */

#include <stdio.h>
#include <string.h>

// Struct to represent a bank account
typedef struct {
    char name[50];
    int account_number;
    float balance;
} BankAccount;

// Function to print the bank account details
void print_account(BankAccount *account) {
    printf("Name: %s\n", account->name);
    printf("Account Number: %d\n", account->account_number);
    printf("Balance: %.2f\n", account->balance);
}

// Function to deposit money into the bank account
void deposit(BankAccount *account, float amount) {
    account->balance += amount;
}

// Function to withdraw money from the bank account
void withdraw(BankAccount *account, float amount) {
    if (amount > account->balance) {
        printf("Insufficient balance.\n");
        return;
    }
    account->balance -= amount;
}

int main() {
    // Create a bank account
    BankAccount account;
    strcpy(account.name, "John Doe");
    account.account_number = 12345;
    account.balance = 500.00;

    // Print the bank account details
    print_account(&account);

    // Deposit money into the bank account
    deposit(&account, 100.00);

    // Withdraw money from the bank account
    withdraw(&account, 200.00);

    // Print the updated bank account details
    print_account(&account);

    return 0;
}