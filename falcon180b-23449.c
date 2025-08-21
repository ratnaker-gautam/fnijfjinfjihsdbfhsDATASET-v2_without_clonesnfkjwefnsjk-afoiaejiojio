//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000

typedef struct {
    int accountNumber;
    char name[50];
    float balance;
} Account;

typedef struct {
    int accountNumberFrom;
    int accountNumberTo;
    float amount;
    char description[100];
} Transaction;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];
int numAccounts = 0;
int numTransactions = 0;

void createAccount(int accountNumber, char* name, float balance) {
    if (numAccounts >= MAX_ACCOUNTS) {
        printf("Maximum number of accounts reached.\n");
        return;
    }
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

void transfer(int accountNumberFrom, int accountNumberTo, float amount, char* description) {
    int fromIndex = findAccount(accountNumberFrom);
    int toIndex = findAccount(accountNumberTo);
    if (fromIndex == -1 || toIndex == -1) {
        printf("One or both accounts not found.\n");
        return;
    }
    if (amount <= 0) {
        printf("Invalid transfer amount.\n");
        return;
    }
    if (accounts[fromIndex].balance < amount) {
        printf("Insufficient balance in account %d.\n", accountNumberFrom);
        return;
    }
    transactions[numTransactions].accountNumberFrom = accountNumberFrom;
    transactions[numTransactions].accountNumberTo = accountNumberTo;
    transactions[numTransactions].amount = amount;
    strcpy(transactions[numTransactions].description, description);
    numTransactions++;
    accounts[fromIndex].balance -= amount;
    accounts[toIndex].balance += amount;
}

void viewTransactions(int accountNumber) {
    int index = findAccount(accountNumber);
    if (index == -1) {
        printf("Account not found.\n");
        return;
    }
    printf("Transactions for account %d:\n", accountNumber);
    for (int i = 0; i < numTransactions; i++) {
        if (transactions[i].accountNumberFrom == accountNumber || transactions[i].accountNumberTo == accountNumber) {
            printf("%d. %s: %.2f\n", i+1, transactions[i].description, transactions[i].amount);
        }
    }
}

int main() {
    createAccount(12345, "John Doe", 1000);
    createAccount(67890, "Jane Smith", 500);
    transfer(12345, 67890, 200, "Payment for services rendered");
    transfer(67890, 12345, 50, "Reimbursement for expenses");
    viewTransactions(12345);
    return 0;
}