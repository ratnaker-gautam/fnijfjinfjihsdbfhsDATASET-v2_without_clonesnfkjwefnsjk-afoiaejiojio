//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000

typedef struct {
    int accountNumber;
    char name[50];
    double balance;
} Account;

typedef struct {
    int accountNumberFrom;
    int accountNumberTo;
    double amount;
    char description[100];
} Transaction;

int numAccounts = 0;
Account accounts[MAX_ACCOUNTS];

int numTransactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void addAccount(int accountNumber, char* name, double balance) {
    accounts[numAccounts].accountNumber = accountNumber;
    strcpy(accounts[numAccounts].name, name);
    accounts[numAccounts].balance = balance;
    numAccounts++;
}

int findAccount(int accountNumber) {
    for (int i = 0; i < numAccounts; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            return i;
        }
    }
    return -1;
}

void addTransaction(int accountNumberFrom, int accountNumberTo, double amount, char* description) {
    int fromIndex = findAccount(accountNumberFrom);
    int toIndex = findAccount(accountNumberTo);

    if (fromIndex == -1 || toIndex == -1) {
        printf("Invalid account number(s).\n");
        return;
    }

    Transaction transaction;
    transaction.accountNumberFrom = accountNumberFrom;
    transaction.accountNumberTo = accountNumberTo;
    transaction.amount = amount;
    strcpy(transaction.description, description);

    transactions[numTransactions++] = transaction;
}

void viewAccounts() {
    printf("Account Number | Name | Balance\n");
    for (int i = 0; i < numAccounts; i++) {
        printf("%d | %s | %.2f\n", accounts[i].accountNumber, accounts[i].name, accounts[i].balance);
    }
}

void viewTransactions() {
    printf("From Account | To Account | Amount | Description\n");
    for (int i = 0; i < numTransactions; i++) {
        printf("%d | %d | %.2f | %s\n", transactions[i].accountNumberFrom, transactions[i].accountNumberTo, transactions[i].amount, transactions[i].description);
    }
}

int main() {
    addAccount(12345, "John Doe", 1000.00);
    addAccount(67890, "Jane Doe", 500.00);

    addTransaction(12345, 67890, 200.00, "Transfer");

    viewAccounts();
    viewTransactions();

    return 0;
}