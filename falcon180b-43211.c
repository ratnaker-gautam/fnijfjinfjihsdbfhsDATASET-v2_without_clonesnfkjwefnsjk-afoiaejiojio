//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structure for a bank account
typedef struct {
    char name[50];
    int accountNumber;
    float balance;
} Account;

// Define structure for a transaction
typedef struct {
    char type[20];
    int amount;
    char description[100];
} Transaction;

// Function prototypes
void createAccount(Account* account);
void deposit(Account* account, float amount);
void withdraw(Account* account, float amount);
void printTransaction(Transaction transaction);
void addTransaction(Account* account, Transaction transaction);

// Main function
int main() {
    Account myAccount;
    createAccount(&myAccount);

    deposit(&myAccount, 1000.00);
    withdraw(&myAccount, 200.00);
    deposit(&myAccount, 500.00);

    printAccount(&myAccount);

    return 0;
}

// Function to create a new bank account
void createAccount(Account* account) {
    printf("Enter your name: ");
    scanf("%s", account->name);

    printf("Enter your account number: ");
    scanf("%d", &account->accountNumber);

    printf("Your account has been created!\n");
}

// Function to deposit money into an account
void deposit(Account* account, float amount) {
    account->balance += amount;
    printf("You have deposited $%.2f into your account.\n", amount);
}

// Function to withdraw money from an account
void withdraw(Account* account, float amount) {
    if (account->balance >= amount) {
        account->balance -= amount;
        printf("You have withdrawn $%.2f from your account.\n", amount);
    } else {
        printf("Insufficient funds.\n");
    }
}

// Function to print account details
void printAccount(Account* account) {
    printf("Name: %s\n", account->name);
    printf("Account Number: %d\n", account->accountNumber);
    printf("Balance: $%.2f\n", account->balance);
}

// Function to add a transaction to an account
void addTransaction(Account* account, Transaction transaction) {
    account->balance += transaction.amount;
    printf("Transaction added: %s - $%.2f\n", transaction.type, transaction.amount);
}

// Function to print transaction details
void printTransaction(Transaction transaction) {
    printf("Type: %s\n", transaction.type);
    printf("Amount: $%.2f\n", transaction.amount);
    printf("Description: %s\n", transaction.description);
}