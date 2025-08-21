//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int accountNumber;
    float balance;
} Account;

typedef struct {
    int accountNumber1;
    int accountNumber2;
    float amount;
    char description[MAX_NAME_LENGTH];
} Transaction;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];

int numAccounts = 0;
int numTransactions = 0;

void addAccount(char* name, int accountNumber) {
    accounts[numAccounts].name[0] = '\0';
    strcat(accounts[numAccounts].name, name);
    accounts[numAccounts].accountNumber = accountNumber;
    accounts[numAccounts].balance = 0.0;
    numAccounts++;
}

int getAccountNumber(char* name) {
    for (int i = 0; i < numAccounts; i++) {
        if (strcmp(accounts[i].name, name) == 0) {
            return accounts[i].accountNumber;
        }
    }
    return -1;
}

void addTransaction(int accountNumber1, int accountNumber2, float amount, char* description) {
    transactions[numTransactions].accountNumber1 = accountNumber1;
    transactions[numTransactions].accountNumber2 = accountNumber2;
    transactions[numTransactions].amount = amount;
    strcpy(transactions[numTransactions].description, description);
    numTransactions++;
}

void printTransactions() {
    printf("Transaction ID\tAccount Number 1\tAccount Number 2\tAmount\tDescription\n");
    for (int i = 0; i < numTransactions; i++) {
        printf("%d\t%d\t%d\t%.2f\t%s\n", i+1, transactions[i].accountNumber1, transactions[i].accountNumber2, transactions[i].amount, transactions[i].description);
    }
}

void printAccounts() {
    printf("Account Number\tName\tBalance\n");
    for (int i = 0; i < numAccounts; i++) {
        printf("%d\t%s\t%.2f\n", accounts[i].accountNumber, accounts[i].name, accounts[i].balance);
    }
}

int main() {
    addAccount("John Doe", 1);
    addAccount("Jane Doe", 2);
    addTransaction(1, 2, 500.00, "Transfer");
    addTransaction(2, 1, 250.00, "Transfer");
    printTransactions();
    printAccounts();
    return 0;
}