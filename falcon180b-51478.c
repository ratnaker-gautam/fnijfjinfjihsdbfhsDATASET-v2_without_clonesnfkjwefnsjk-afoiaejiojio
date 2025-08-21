//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 1000
#define MAX_TRANSACTIONS 10000
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    int accountNumber;
    char name[MAX_NAME_LENGTH];
    int balance;
} Account;

typedef struct {
    int accountNumberFrom;
    int accountNumberTo;
    char description[MAX_NAME_LENGTH];
    int amount;
    char date[MAX_AMOUNT_LENGTH];
} Transaction;

int numAccounts = 0;
Account accounts[MAX_ACCOUNTS];

int numTransactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void addAccount(int accountNumber, char* name, int balance) {
    accounts[numAccounts].accountNumber = accountNumber;
    strncpy(accounts[numAccounts].name, name, MAX_NAME_LENGTH);
    accounts[numAccounts].balance = balance;
    numAccounts++;
}

void addTransaction(int accountNumberFrom, int accountNumberTo, char* description, int amount, char* date) {
    transactions[numTransactions].accountNumberFrom = accountNumberFrom;
    transactions[numTransactions].accountNumberTo = accountNumberTo;
    strncpy(transactions[numTransactions].description, description, MAX_NAME_LENGTH);
    transactions[numTransactions].amount = amount;
    strncpy(transactions[numTransactions].date, date, MAX_AMOUNT_LENGTH);
    numTransactions++;
}

void printAccounts() {
    printf("Accounts:\n");
    for (int i = 0; i < numAccounts; i++) {
        printf("%d - %s - %d\n", accounts[i].accountNumber, accounts[i].name, accounts[i].balance);
    }
}

void printTransactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < numTransactions; i++) {
        printf("%d -> %d - %s - %d - %s\n", transactions[i].accountNumberFrom, transactions[i].accountNumberTo, transactions[i].description, transactions[i].amount, transactions[i].date);
    }
}

int main() {
    addAccount(1, "John Doe", 1000);
    addAccount(2, "Jane Doe", 2000);
    addTransaction(1, 2, "Transfer", 500, "2022-01-01");
    addTransaction(2, 1, "Transfer", 300, "2022-01-02");

    printAccounts();
    printTransactions();

    return 0;
}