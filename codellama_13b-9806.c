//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: inquisitive
/*
*  Banking Record System Example Program
*
*  In this program, a banking record system is implemented.
*  The program allows users to create an account, deposit money, withdraw money, and check their account balance.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the account structure
typedef struct {
    char name[50];
    int balance;
} Account;

// Function to create a new account
void createAccount(Account *account, char *name, int balance) {
    strcpy(account->name, name);
    account->balance = balance;
}

// Function to deposit money into an account
void deposit(Account *account, int amount) {
    account->balance += amount;
}

// Function to withdraw money from an account
void withdraw(Account *account, int amount) {
    if (account->balance >= amount) {
        account->balance -= amount;
    } else {
        printf("Insufficient funds.\n");
    }
}

// Function to check the balance of an account
void checkBalance(Account *account) {
    printf("Balance: %d\n", account->balance);
}

// Main function
int main() {
    // Declare an account variable
    Account account;

    // Create an account
    createAccount(&account, "John Doe", 1000);

    // Deposit money into the account
    deposit(&account, 500);

    // Withdraw money from the account
    withdraw(&account, 200);

    // Check the balance of the account
    checkBalance(&account);

    return 0;
}