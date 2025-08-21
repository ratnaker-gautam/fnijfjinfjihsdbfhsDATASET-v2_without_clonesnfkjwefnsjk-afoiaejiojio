//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int accountNumber;
    float balance;
} Account;

typedef struct {
    int accountNumber;
    char type;
    float amount;
    char description[MAX_NAME_LENGTH];
} Transaction;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_ACCOUNTS][MAX_TRANSACTIONS];

int numAccounts = 0;

void addAccount(char *name, int accountNumber) {
    strcpy(accounts[numAccounts].name, name);
    accounts[numAccounts].accountNumber = accountNumber;
    accounts[numAccounts].balance = 0;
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

void addTransaction(int accountNumber, char type, float amount, char *description) {
    int accountIndex = findAccount(accountNumber);
    if (accountIndex == -1) {
        printf("Account not found.\n");
        return;
    }
    int transactionIndex = 0;
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        if (transactions[accountIndex][i].type == '\0') {
            transactionIndex = i;
            break;
        }
    }
    strcpy(transactions[accountIndex][transactionIndex].description, description);
    transactions[accountIndex][transactionIndex].type = type;
    transactions[accountIndex][transactionIndex].amount = amount;
    printf("Transaction added.\n");
}

void viewTransactions(int accountNumber) {
    int accountIndex = findAccount(accountNumber);
    if (accountIndex == -1) {
        printf("Account not found.\n");
        return;
    }
    printf("Account %d transactions:\n", accounts[accountIndex].accountNumber);
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        if (transactions[accountIndex][i].type!= '\0') {
            printf("%c - %s - $%.2f\n", transactions[accountIndex][i].type, transactions[accountIndex][i].description, transactions[accountIndex][i].amount);
        }
    }
}

int main() {
    addAccount("John Doe", 123456);
    addAccount("Jane Smith", 789012);
    addTransaction(123456, 'D', 1000, "Deposit");
    addTransaction(123456, 'W', 500, "Withdrawal");
    viewTransactions(123456);
    return 0;
}