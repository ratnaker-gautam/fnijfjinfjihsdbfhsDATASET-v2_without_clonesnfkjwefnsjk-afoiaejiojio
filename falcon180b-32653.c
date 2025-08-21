//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a bank transaction
typedef struct {
    char date[10];
    char type[20];
    float amount;
} Transaction;

// Define the structure of a bank account
typedef struct {
    char name[50];
    char accountNumber[10];
    float balance;
    Transaction transactions[100];
    int numTransactions;
} BankAccount;

// Define function prototypes
void initializeAccount(BankAccount* account);
void addTransaction(BankAccount* account, Transaction transaction);
void displayTransactions(BankAccount* account);
void calculateTotalTransactions(BankAccount* account);

int main() {
    BankAccount myAccount;
    initializeAccount(&myAccount);

    // Example transactions
    Transaction transaction1 = { "2022-01-01", "Deposit", 1000.00 };
    Transaction transaction2 = { "2022-01-05", "Withdrawal", 200.00 };
    Transaction transaction3 = { "2022-01-10", "Deposit", 500.00 };

    addTransaction(&myAccount, transaction1);
    addTransaction(&myAccount, transaction2);
    addTransaction(&myAccount, transaction3);

    displayTransactions(&myAccount);
    calculateTotalTransactions(&myAccount);

    return 0;
}

void initializeAccount(BankAccount* account) {
    strcpy(account->name, "");
    strcpy(account->accountNumber, "");
    account->balance = 0.00;
    account->numTransactions = 0;
}

void addTransaction(BankAccount* account, Transaction transaction) {
    if (account->numTransactions == 100) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }

    strcpy(account->transactions[account->numTransactions].date, transaction.date);
    strcpy(account->transactions[account->numTransactions].type, transaction.type);
    account->transactions[account->numTransactions].amount = transaction.amount;
    account->numTransactions++;
}

void displayTransactions(BankAccount* account) {
    printf("Name: %s\n", account->name);
    printf("Account Number: %s\n", account->accountNumber);
    printf("Balance: $%.2f\n", account->balance);
    printf("Number of Transactions: %d\n", account->numTransactions);

    printf("\nTransactions:\n");
    for (int i = 0; i < account->numTransactions; i++) {
        printf("Date: %s\n", account->transactions[i].date);
        printf("Type: %s\n", account->transactions[i].type);
        printf("Amount: $%.2f\n\n", account->transactions[i].amount);
    }
}

void calculateTotalTransactions(BankAccount* account) {
    float totalTransactions = 0.00;

    for (int i = 0; i < account->numTransactions; i++) {
        if (strcmp(account->transactions[i].type, "Deposit") == 0) {
            totalTransactions += account->transactions[i].amount;
        } else if (strcmp(account->transactions[i].type, "Withdrawal") == 0) {
            totalTransactions -= account->transactions[i].amount;
        }
    }

    printf("Total Transactions: $%.2f\n", totalTransactions);
}