//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for a transaction
typedef struct {
    char description[50];
    float amount;
    char category[20];
} Transaction;

// Define the structure for an account
typedef struct {
    char name[30];
    float balance;
    Transaction transactions[100];
    int numTransactions;
} Account;

// Function prototypes
void createAccount(Account* account);
void deposit(Account* account, float amount, char* description, char* category);
void withdraw(Account* account, float amount, char* description, char* category);
void printTransactions(Account* account);
void printAccountSummary(Account* account);

int main() {
    Account myAccount;
    createAccount(&myAccount);

    deposit(&myAccount, 1000.00, "Initial deposit", "Income");
    withdraw(&myAccount, 50.00, "ATM withdrawal", "Expense");
    deposit(&myAccount, 500.00, "Paycheck", "Income");
    withdraw(&myAccount, 200.00, "Groceries", "Expense");

    printTransactions(&myAccount);
    printAccountSummary(&myAccount);

    return 0;
}

// Create a new account with default values
void createAccount(Account* account) {
    strcpy(account->name, "My Account");
    account->balance = 0.00;
    account->numTransactions = 0;
}

// Deposit money into the account
void deposit(Account* account, float amount, char* description, char* category) {
    Transaction transaction;
    strcpy(transaction.description, description);
    strcpy(transaction.category, category);
    transaction.amount = amount;

    account->transactions[account->numTransactions] = transaction;
    account->numTransactions++;
    account->balance += amount;
}

// Withdraw money from the account
void withdraw(Account* account, float amount, char* description, char* category) {
    Transaction transaction;
    strcpy(transaction.description, description);
    strcpy(transaction.category, category);
    transaction.amount = -amount;

    account->transactions[account->numTransactions] = transaction;
    account->numTransactions++;
    account->balance -= amount;
}

// Print all transactions in the account
void printTransactions(Account* account) {
    printf("Transactions:\n");
    for (int i = 0; i < account->numTransactions; i++) {
        Transaction transaction = account->transactions[i];
        printf("%s - $%.2f - %s\n", transaction.description, transaction.amount, transaction.category);
    }
}

// Print a summary of the account balance and number of transactions
void printAccountSummary(Account* account) {
    printf("\nAccount Summary:\n");
    printf("Name: %s\n", account->name);
    printf("Balance: $%.2f\n", account->balance);
    printf("Number of transactions: %d\n", account->numTransactions);
}