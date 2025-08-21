//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: artistic
/*
 *  BANKING RECORD SYSTEM
 *
 *  A program to manage banking records for a bank.
 *  Includes features such as account creation, deposit,
 *  withdrawal, and account information retrieval.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 256
#define MAX_ACCOUNTS 1000

// Structure to store bank account information
typedef struct {
    char name[MAX_NAME];
    int account_no;
    float balance;
} Account;

// Function to create a new account
void create_account(Account *account, char *name, int account_no, float balance) {
    strcpy(account->name, name);
    account->account_no = account_no;
    account->balance = balance;
}

// Function to deposit money into an account
void deposit(Account *account, float amount) {
    account->balance += amount;
}

// Function to withdraw money from an account
void withdraw(Account *account, float amount) {
    account->balance -= amount;
}

// Function to get the balance of an account
float get_balance(Account *account) {
    return account->balance;
}

// Function to get the account number of an account
int get_account_no(Account *account) {
    return account->account_no;
}

// Function to print the information of an account
void print_account(Account *account) {
    printf("Name: %s\n", account->name);
    printf("Account No.: %d\n", account->account_no);
    printf("Balance: %.2f\n", account->balance);
}

int main() {
    // Initialize the array of accounts
    Account accounts[MAX_ACCOUNTS];

    // Create some accounts
    create_account(&accounts[0], "Alice", 123456, 1000.00);
    create_account(&accounts[1], "Bob", 234567, 2000.00);
    create_account(&accounts[2], "Charlie", 345678, 3000.00);

    // Print the information of an account
    print_account(&accounts[1]);

    // Deposit money into an account
    deposit(&accounts[0], 500.00);
    printf("New balance: %.2f\n", get_balance(&accounts[0]));

    // Withdraw money from an account
    withdraw(&accounts[1], 1000.00);
    printf("New balance: %.2f\n", get_balance(&accounts[1]));

    // Get the account number of an account
    int account_no = get_account_no(&accounts[2]);
    printf("Account number: %d\n", account_no);

    return 0;
}