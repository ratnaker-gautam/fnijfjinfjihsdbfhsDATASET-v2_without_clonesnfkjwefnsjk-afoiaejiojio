//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Account structure
typedef struct account {
    char name[50];  // Customer's name
    char account_number[20];  // Account number
    double balance;  // Account balance
} account;

// Initialize account
account create_account(char *name, char *account_number, double balance) {
    account new_account;
    strcpy(new_account.name, name);
    strcpy(new_account.account_number, account_number);
    new_account.balance = balance;
    return new_account;
}

// Deposit money into account
void deposit(account *acc, double amount) {
    acc->balance += amount;
    printf("Deposited %.2f into account %s\n", amount, acc->account_number);
}

// Withdraw money from account
void withdraw(account *acc, double amount) {
    if (amount > acc->balance) {
        printf("Insufficient funds in account %s\n", acc->account_number);
        return;
    }
    acc->balance -= amount;
    printf("Withdrew %.2f from account %s\n", amount, acc->account_number);
}

// Transfer money between accounts
void transfer(account *acc1, account *acc2, double amount) {
    if (amount > acc1->balance) {
        printf("Insufficient funds in account %s\n", acc1->account_number);
        return;
    }
    acc1->balance -= amount;
    acc2->balance += amount;
    printf("Transferred %.2f from account %s to account %s\n", amount, acc1->account_number, acc2->account_number);
}

// Display account details
void display_account(account acc) {
    printf("Name: %s\n", acc.name);
    printf("Account Number: %s\n", acc.account_number);
    printf("Balance: %.2f\n\n", acc.balance);
}

// Main function
int main() {
    // Create two sample accounts
    account acc1 = create_account("John Doe", "SVB123456", 1000.00);
    account acc2 = create_account("Jane Smith", "SVB654321", 500.00);

    // Display account details
    printf("Account 1 Details:\n");
    display_account(acc1);

    printf("Account 2 Details:\n");
    display_account(acc2);

    // Deposit money into account 1
    deposit(&acc1, 200.00);

    // Withdraw money from account 2
    withdraw(&acc2, 100.00);

    // Transfer money from account 1 to account 2
    transfer(&acc1, &acc2, 150.00);

    // Display account details again
    printf("Account 1 Details:\n");
    display_account(acc1);

    printf("Account 2 Details:\n");
    display_account(acc2);

    return 0;
}