//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: optimized
// Banking Record System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store account information
struct Account {
    char name[50];
    char address[100];
    int balance;
};

// Function to print account information
void print_account(struct Account *account) {
    printf("Name: %s\n", account->name);
    printf("Address: %s\n", account->address);
    printf("Balance: %d\n", account->balance);
}

// Function to deposit amount into account
void deposit(struct Account *account, int amount) {
    account->balance += amount;
}

// Function to withdraw amount from account
void withdraw(struct Account *account, int amount) {
    if (account->balance >= amount) {
        account->balance -= amount;
    } else {
        printf("Insufficient balance.\n");
    }
}

int main() {
    // Declare and initialize account
    struct Account account;
    strcpy(account.name, "John Doe");
    strcpy(account.address, "123 Main St");
    account.balance = 1000;

    // Print account information
    print_account(&account);

    // Deposit and withdraw amount
    deposit(&account, 500);
    withdraw(&account, 200);

    // Print updated account information
    print_account(&account);

    return 0;
}