//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000
#define MAX_ACCOUNT_NAME 50
#define MAX_ACCOUNT_NUMBER 20
#define MAX_TRANSACTION_TYPE 20
#define MAX_TRANSACTION_AMOUNT 50
#define MAX_TRANSACTION_DATE 20

typedef struct {
    char accountName[MAX_ACCOUNT_NAME];
    char accountNumber[MAX_ACCOUNT_NUMBER];
    double balance;
} Account;

typedef struct {
    char transactionType[MAX_TRANSACTION_TYPE];
    double transactionAmount;
    char transactionDate[MAX_TRANSACTION_DATE];
} Transaction;

int numAccounts = 0;
int numTransactions = 0;

void addAccount(Account* account) {
    numAccounts++;
}

void addTransaction(Transaction* transaction) {
    numTransactions++;
}

void displayAccounts(Account* accounts) {
    printf("Accounts:\n");
    for (int i = 0; i < numAccounts; i++) {
        printf("Name: %s\n", accounts[i].accountName);
        printf("Number: %s\n", accounts[i].accountNumber);
        printf("Balance: $%.2f\n", accounts[i].balance);
        printf("\n");
    }
}

void displayTransactions(Transaction* transactions) {
    printf("Transactions:\n");
    for (int i = 0; i < numTransactions; i++) {
        printf("Type: %s\n", transactions[i].transactionType);
        printf("Amount: $%.2f\n", transactions[i].transactionAmount);
        printf("Date: %s\n", transactions[i].transactionDate);
        printf("\n");
    }
}

int main() {
    // Initialize accounts and transactions
    Account accounts[MAX_ACCOUNTS];
    Transaction transactions[MAX_TRANSACTIONS];

    // Add accounts
    addAccount(accounts);
    addAccount(accounts);
    addAccount(accounts);

    // Add transactions
    addTransaction(transactions);
    addTransaction(transactions);
    addTransaction(transactions);

    // Display accounts and transactions
    displayAccounts(accounts);
    displayTransactions(transactions);

    return 0;
}