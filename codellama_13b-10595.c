//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store information about a bank account
struct Account {
    int account_number;
    char name[50];
    float balance;
};

// Function to print the account information
void print_account(struct Account* account) {
    printf("Account Number: %d\n", account->account_number);
    printf("Name: %s\n", account->name);
    printf("Balance: %f\n", account->balance);
}

// Function to deposit money into an account
void deposit(struct Account* account, float amount) {
    account->balance += amount;
}

// Function to withdraw money from an account
void withdraw(struct Account* account, float amount) {
    if (account->balance >= amount) {
        account->balance -= amount;
    } else {
        printf("Insufficient balance to withdraw\n");
    }
}

// Function to transfer money between accounts
void transfer(struct Account* from_account, struct Account* to_account, float amount) {
    if (from_account->balance >= amount) {
        from_account->balance -= amount;
        to_account->balance += amount;
    } else {
        printf("Insufficient balance to transfer\n");
    }
}

int main() {
    // Create two accounts
    struct Account account1 = {123456, "John Doe", 1000.00};
    struct Account account2 = {654321, "Jane Doe", 2000.00};

    // Print the account information
    print_account(&account1);
    print_account(&account2);

    // Deposit money into the first account
    deposit(&account1, 1000.00);
    print_account(&account1);

    // Withdraw money from the first account
    withdraw(&account1, 500.00);
    print_account(&account1);

    // Transfer money between accounts
    transfer(&account1, &account2, 500.00);
    print_account(&account1);
    print_account(&account2);

    return 0;
}