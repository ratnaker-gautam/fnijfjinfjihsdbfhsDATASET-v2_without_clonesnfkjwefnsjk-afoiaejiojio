//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Define the maximum number of accounts
#define MAX_ACCOUNTS 100

// Define the struct for an account
typedef struct {
    int account_number;
    char *name;
    double balance;
} account;

// Array of accounts
account accounts[MAX_ACCOUNTS];

// Number of accounts
int num_accounts = 0;

// Function to create a new account
void create_account(int account_number, char *name, double balance) {
    // Check if the account number is valid
    if (account_number <= 0) {
        printf("Invalid account number\n");
        return;
    }

    // Check if the name is valid
    if (name == NULL || strlen(name) == 0) {
        printf("Invalid name\n");
        return;
    }

    // Check if the balance is valid
    if (balance < 0) {
        printf("Invalid balance\n");
        return;
    }

    // Create the new account
    account new_account = {account_number, name, balance};

    // Add the new account to the array of accounts
    accounts[num_accounts++] = new_account;

    printf("Account created successfully\n");
}

// Function to deposit money into an account
void deposit_money(int account_number, double amount) {
    // Check if the account number is valid
    if (account_number <= 0) {
        printf("Invalid account number\n");
        return;
    }

    // Find the account with the given account number
    account *account = NULL;
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            account = &accounts[i];
            break;
        }
    }

    // Check if the account was found
    if (account == NULL) {
        printf("Account not found\n");
        return;
    }

    // Check if the amount is valid
    if (amount <= 0) {
        printf("Invalid amount\n");
        return;
    }

    // Deposit the money into the account
    account->balance += amount;

    printf("Deposit successful\n");
}

// Function to withdraw money from an account
void withdraw_money(int account_number, double amount) {
    // Check if the account number is valid
    if (account_number <= 0) {
        printf("Invalid account number\n");
        return;
    }

    // Find the account with the given account number
    account *account = NULL;
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            account = &accounts[i];
            break;
        }
    }

    // Check if the account was found
    if (account == NULL) {
        printf("Account not found\n");
        return;
    }

    // Check if the amount is valid
    if (amount <= 0) {
        printf("Invalid amount\n");
        return;
    }

    // Withdraw the money from the account
    account->balance -= amount;

    printf("Withdrawal successful\n");
}

// Function to transfer money from one account to another
void transfer_money(int from_account_number, int to_account_number, double amount) {
    // Check if the from account number is valid
    if (from_account_number <= 0) {
        printf("Invalid from account number\n");
        return;
    }

    // Check if the to account number is valid
    if (to_account_number <= 0) {
        printf("Invalid to account number\n");
        return;
    }

    // Find the from account
    account *from_account = NULL;
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == from_account_number) {
            from_account = &accounts[i];
            break;
        }
    }

    // Check if the from account was found
    if (from_account == NULL) {
        printf("From account not found\n");
        return;
    }

    // Find the to account
    account *to_account = NULL;
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == to_account_number) {
            to_account = &accounts[i];
            break;
        }
    }

    // Check if the to account was found
    if (to_account == NULL) {
        printf("To account not found\n");
        return;
    }

    // Check if the amount is valid
    if (amount <= 0) {
        printf("Invalid amount\n");
        return;
    }

    // Transfer the money from the from account to the to account
    from_account->balance -= amount;
    to_account->balance += amount;

    printf("Transfer successful\n");
}

// Function to print the details of an account
void print_account(account account) {
    printf("Account Number: %d\n", account.account_number);
    printf("Name: %s\n", account.name);
    printf("Balance: %.2f\n", account.balance);
    printf("\n");
}

// Function to print the details of all accounts
void print_all_accounts() {
    for (int i = 0; i < num_accounts; i++) {
        print_account(accounts[i]);
    }
}

// Main function
int main() {
    // Create some accounts
    create_account(123456, "John Doe", 1000.00);
    create_account(654321, "Jane Doe", 2000.00);
    create_account(789012, "Tom Green", 3000.00);

    // Print the details of all accounts
    print_all_accounts();

    // Deposit money into an account
    deposit_money(123456, 500.00);

    // Withdraw money from an account
    withdraw_money(654321, 1000.00);

    // Transfer money from one account to another
    transfer_money(789012, 123456, 200.00);

    // Print the details of all accounts
    print_all_accounts();

    return 0;
}