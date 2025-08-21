//MISTRAL-7B DATASET v1.0 Category: Database simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the structure for a simple bank account
typedef struct Account {
    int accountNumber;
    char name[50];
    double balance;
} Account;

// Function to generate a random account number
int generateAccountNumber() {
    int accountNumber;
    time_t t;

    // Use the current time to seed the random number generator
    srand((unsigned)time(&t));

    // Generate a random number between 100000 and 999999
    accountNumber = rand() % 900000 + 100000;

    return accountNumber;
}

// Function to create a new account
Account createAccount(char* name) {
    Account newAccount;

    // Generate a new account number
    newAccount.accountNumber = generateAccountNumber();

    // Set the name and balance to zero
    strcpy(newAccount.name, name);
    newAccount.balance = 0.0;

    return newAccount;
}

// Function to deposit an amount into an account
void deposit(Account* account, double amount) {
    account->balance += amount;
}

// Function to withdraw an amount from an account
void withdraw(Account* account, double amount) {
    if (account->balance >= amount) {
        account->balance -= amount;
    } else {
        printf("Error: Insufficient funds.\n");
    }
}

// Function to print the details of an account
void printAccount(Account account) {
    printf("Account Number: %d\n", account.accountNumber);
    printf("Name: %s\n", account.name);
    printf("Balance: $%.2f\n", account.balance);
}

// Main function
int main() {
    Account myAccount;
    Account yourAccount;
    char name[50];

    // Create two new accounts
    printf("Creating accounts...\n");
    strcpy(name, "John Doe");
    myAccount = createAccount(name);
    strcpy(name, "Jane Doe");
    yourAccount = createAccount(name);

    // Deposit some money into my account
    printf("\nDepositing $500.00 into my account...\n");
    deposit(&myAccount, 500.0);

    // Withdraw $200.00 from my account
    printf("\nWithdrawing $200.00 from my account...\n");
    withdraw(&myAccount, 200.0);

    // Deposit $1000.00 into your account
    printf("\nDepositing $1000.00 into your account...\n");
    deposit(&yourAccount, 1000.0);

    // Print the details of both accounts
    printf("\nAccount Details:\n");
    printAccount(myAccount);
    printAccount(yourAccount);

    return 0;
}