//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 1000
#define MAX_TRANSACTIONS 10000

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

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];
int numAccounts = 0;
int numTransactions = 0;

void createAccount(int accountNumber, char* name, double initialBalance) {
    accounts[numAccounts].accountNumber = accountNumber;
    strcpy(accounts[numAccounts].name, name);
    accounts[numAccounts].balance = initialBalance;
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

void deposit(int accountNumberFrom, double amount) {
    int indexFrom = findAccount(accountNumberFrom);
    if (indexFrom == -1) {
        printf("Account not found.\n");
        return;
    }
    accounts[indexFrom].balance += amount;
    printf("Deposit successful.\n");
}

void withdraw(int accountNumberFrom, double amount) {
    int indexFrom = findAccount(accountNumberFrom);
    if (indexFrom == -1) {
        printf("Account not found.\n");
        return;
    }
    if (accounts[indexFrom].balance < amount) {
        printf("Insufficient funds.\n");
        return;
    }
    accounts[indexFrom].balance -= amount;
    printf("Withdrawal successful.\n");
}

void transfer(int accountNumberFrom, int accountNumberTo, double amount) {
    int indexFrom = findAccount(accountNumberFrom);
    int indexTo = findAccount(accountNumberTo);
    if (indexFrom == -1 || indexTo == -1) {
        printf("Account not found.\n");
        return;
    }
    if (accounts[indexFrom].balance < amount) {
        printf("Insufficient funds.\n");
        return;
    }
    accounts[indexFrom].balance -= amount;
    accounts[indexTo].balance += amount;
    printf("Transfer successful.\n");
    Transaction transaction;
    transaction.accountNumberFrom = accountNumberFrom;
    transaction.accountNumberTo = accountNumberTo;
    transaction.amount = amount;
    strcpy(transaction.description, "Transfer");
    transactions[numTransactions++] = transaction;
}

void printAccounts() {
    printf("Accounts:\n");
    for (int i = 0; i < numAccounts; i++) {
        printf("%d: %s - $%.2f\n", accounts[i].accountNumber, accounts[i].name, accounts[i].balance);
    }
}

void printTransactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < numTransactions; i++) {
        printf("%d: %s - $%.2f - %s\n", transactions[i].accountNumberFrom, accounts[transactions[i].accountNumberFrom].name, transactions[i].amount, transactions[i].description);
    }
}

int main() {
    createAccount(12345, "John Doe", 1000);
    createAccount(67890, "Jane Doe", 500);
    deposit(12345, 200);
    withdraw(12345, 50);
    transfer(12345, 67890, 300);
    printAccounts();
    printTransactions();
    return 0;
}