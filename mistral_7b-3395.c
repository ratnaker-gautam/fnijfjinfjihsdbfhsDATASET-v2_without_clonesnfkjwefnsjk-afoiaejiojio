//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct to represent a bank account
typedef struct {
    int account_number;
    char name[50];
    float balance;
} Account;

// Function to create a new account
Account create_account(int account_number, const char* name, float initial_balance) {
    Account new_account;
    strcpy(new_account.name, name);
    new_account.account_number = account_number;
    new_account.balance = initial_balance;
    return new_account;
}

// Function to deposit money into an account
void deposit(Account* account, float amount) {
    account->balance += amount;
}

// Function to withdraw money from an account
void withdraw(Account* account, float amount) {
    if (account->balance >= amount) {
        account->balance -= amount;
    } else {
        printf("Insufficient funds\n");
    }
}

// Function to print account information
void print_account(const Account* account) {
    printf("Account Number: %d\n", account->account_number);
    printf("Name: %s\n", account->name);
    printf("Balance: %.2f\n", account->balance);
}

// Array to store all accounts
#define MAX_ACCOUNTS 100
Account accounts[MAX_ACCOUNTS];
int num_accounts = 0;

int main() {
    // Create a new account for John Doe with an initial balance of 1000
    Account john = create_account(12345, "John Doe", 1000);

    // Deposit 500 into John's account
    deposit(&john, 500);

    // Print John's account information
    print_account(&john);

    // Add John's account to the array of accounts
    accounts[num_accounts++] = john;

    // Create a new account for Jane Doe with an initial balance of 500
    Account jane = create_account(67890, "Jane Doe", 500);

    // Withdraw 200 from Jane's account
    withdraw(&jane, 200);

    // Print Jane's account information
    print_account(&jane);

    // Add Jane's account to the array of accounts
    accounts[num_accounts++] = jane;

    // Print all account information
    for (int i = 0; i < num_accounts; i++) {
        print_account(&accounts[i]);
    }

    return 0;
}