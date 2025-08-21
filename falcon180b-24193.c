//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 10
#define MAX_NAME_LEN 50
#define MAX_AMOUNT_LEN 10

typedef struct {
    int accountNumber;
    char name[MAX_NAME_LEN];
    float balance;
} Account;

typedef struct {
    int accountNumberFrom;
    int accountNumberTo;
    char description[MAX_NAME_LEN];
    float amount;
} Transaction;

int numAccounts = 0;
Account accounts[MAX_ACCOUNTS];

int addAccount(int accountNumber, char* name, float balance) {
    if (numAccounts >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return -1;
    }

    accounts[numAccounts].accountNumber = accountNumber;
    strcpy(accounts[numAccounts].name, name);
    accounts[numAccounts].balance = balance;

    numAccounts++;
    return 0;
}

int findAccount(int accountNumber) {
    for (int i = 0; i < numAccounts; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            return i;
        }
    }

    return -1;
}

int numTransactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

int addTransaction(int accountNumberFrom, int accountNumberTo, char* description, float amount) {
    if (numTransactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return -1;
    }

    transactions[numTransactions].accountNumberFrom = accountNumberFrom;
    transactions[numTransactions].accountNumberTo = accountNumberTo;
    strcpy(transactions[numTransactions].description, description);
    transactions[numTransactions].amount = amount;

    numTransactions++;
    return 0;
}

int main() {
    addAccount(1001, "John Doe", 1000.00);
    addAccount(1002, "Jane Doe", 2000.00);

    addTransaction(1001, 1002, "Transfer", 500.00);

    printf("Account %d has $%.2f\n", 1001, accounts[0].balance);
    printf("Account %d has $%.2f\n", 1002, accounts[1].balance);

    return 0;
}