//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000
#define ACCOUNT_NUMBER_LENGTH 10
#define TRANSACTION_TYPE_LENGTH 20
#define TRANSACTION_AMOUNT_LENGTH 10

typedef struct {
    char accountNumber[ACCOUNT_NUMBER_LENGTH];
    char name[50];
    float balance;
} Account;

typedef struct {
    char transactionType[TRANSACTION_TYPE_LENGTH];
    char accountNumberFrom[ACCOUNT_NUMBER_LENGTH];
    char accountNumberTo[ACCOUNT_NUMBER_LENGTH];
    float amount;
} Transaction;

int numAccounts = 0;
Account accounts[MAX_ACCOUNTS];

int numTransactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void createAccount(char* name, float balance) {
    strcpy(accounts[numAccounts].name, name);
    accounts[numAccounts].balance = balance;
    strcpy(accounts[numAccounts].accountNumber, "A");
    numAccounts++;
}

int findAccount(char* accountNumber) {
    for (int i = 0; i < numAccounts; i++) {
        if (strcmp(accounts[i].accountNumber, accountNumber) == 0) {
            return i;
        }
    }
    return -1;
}

void createTransaction(char* transactionType, char* accountNumberFrom, char* accountNumberTo, float amount) {
    strcpy(transactions[numTransactions].transactionType, transactionType);
    strcpy(transactions[numTransactions].accountNumberFrom, accountNumberFrom);
    strcpy(transactions[numTransactions].accountNumberTo, accountNumberTo);
    transactions[numTransactions].amount = amount;
    numTransactions++;
}

void displayAccounts() {
    printf("Accounts:\n");
    for (int i = 0; i < numAccounts; i++) {
        printf("Name: %s\n", accounts[i].name);
        printf("Account Number: %s\n", accounts[i].accountNumber);
        printf("Balance: $%.2f\n\n", accounts[i].balance);
    }
}

void displayTransactions() {
    printf("Transactions:\n");
    for (int i = 0; i < numTransactions; i++) {
        printf("Transaction Type: %s\n", transactions[i].transactionType);
        printf("From Account Number: %s\n", transactions[i].accountNumberFrom);
        printf("To Account Number: %s\n", transactions[i].accountNumberTo);
        printf("Amount: $%.2f\n\n", transactions[i].amount);
    }
}

int main() {
    createAccount("John Doe", 1000.00);
    createAccount("Jane Doe", 500.00);
    displayAccounts();

    createTransaction("Deposit", "A", "A", 200.00);
    createTransaction("Withdrawal", "A", "A", 50.00);
    createTransaction("Transfer", "A", "B", 300.00);
    displayTransactions();

    return 0;
}