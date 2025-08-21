//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a bank account
typedef struct {
    int account_number;
    char name[50];
    char address[100];
    float balance;
} BankAccount;

// Function to create a new bank account
void create_account(BankAccount* account, int account_number, char* name, char* address, float balance) {
    strcpy(account->name, name);
    strcpy(account->address, address);
    account->account_number = account_number;
    account->balance = balance;
}

// Function to display a bank account
void display_account(BankAccount account) {
    printf("Account Number: %d\n", account.account_number);
    printf("Name: %s\n", account.name);
    printf("Address: %s\n", account.address);
    printf("Balance: $%.2f\n", account.balance);
}

// Function to deposit money into a bank account
void deposit_money(BankAccount* account, float amount) {
    account->balance += amount;
}

// Function to withdraw money from a bank account
void withdraw_money(BankAccount* account, float amount) {
    if (account->balance >= amount) {
        account->balance -= amount;
    } else {
        printf("Insufficient funds.\n");
    }
}

// Function to transfer money between two bank accounts
void transfer_money(BankAccount* from_account, BankAccount* to_account, float amount) {
    if (from_account->balance >= amount) {
        from_account->balance -= amount;
        to_account->balance += amount;
    } else {
        printf("Insufficient funds.\n");
    }
}

int main() {
    // Create two bank accounts
    BankAccount account1, account2;
    create_account(&account1, 12345, "John Doe", "123 Main St.", 1000.00);
    create_account(&account2, 67890, "Jane Smith", "456 Maple Ave.", 500.00);

    // Display the initial balances of both accounts
    printf("Initial Balances:\n");
    display_account(account1);
    display_account(account2);

    // Deposit money into account 1
    deposit_money(&account1, 200.00);
    printf("\nDeposited $200 into account 1:\n");
    display_account(account1);

    // Withdraw money from account 2
    withdraw_money(&account2, 100.00);
    printf("\nWithdrew $100 from account 2:\n");
    display_account(account2);

    // Transfer money from account 1 to account 2
    transfer_money(&account1, &account2, 250.00);
    printf("\nTransferred $250 from account 1 to account 2:\n");
    display_account(account1);
    display_account(account2);

    return 0;
}