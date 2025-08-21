//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000

typedef struct {
    int accountNumber;
    char accountHolder[50];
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

void createAccount(int accountNumber, char* accountHolder, float balance) {
    accounts[numAccounts].accountNumber = accountNumber;
    strcpy(accounts[numAccounts].accountHolder, accountHolder);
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

void deposit(int accountNumber, float amount) {
    int index = findAccount(accountNumber);
    if (index!= -1) {
        accounts[index].balance += amount;
    }
}

void withdraw(int accountNumber, float amount) {
    int index = findAccount(accountNumber);
    if (index!= -1) {
        if (accounts[index].balance >= amount) {
            accounts[index].balance -= amount;
        } else {
            printf("Insufficient funds.\n");
        }
    }
}

void transfer(int fromAccountNumber, int toAccountNumber, float amount) {
    int fromIndex = findAccount(fromAccountNumber);
    int toIndex = findAccount(toAccountNumber);
    if (fromIndex!= -1 && toIndex!= -1) {
        if (accounts[fromIndex].balance >= amount) {
            accounts[fromIndex].balance -= amount;
            accounts[toIndex].balance += amount;
            Transaction transaction;
            transaction.accountNumberFrom = fromAccountNumber;
            transaction.accountNumberTo = toAccountNumber;
            transaction.amount = amount;
            strcpy(transaction.description, "Transfer");
            numTransactions++;
        } else {
            printf("Insufficient funds.\n");
        }
    }
}

void viewAccounts() {
    printf("Account Number\tAccount Holder\tBalance\n");
    for (int i = 0; i < numAccounts; i++) {
        printf("%d\t%s\t%.2f\n", accounts[i].accountNumber, accounts[i].accountHolder, accounts[i].balance);
    }
}

void viewTransactions() {
    printf("Account Number From\tAccount Number To\tAmount\tDescription\n");
    for (int i = 0; i < numTransactions; i++) {
        printf("%d\t%d\t%.2f\t%s\n", transactions[i].accountNumberFrom, transactions[i].accountNumberTo, transactions[i].amount, transactions[i].description);
    }
}

int main() {
    createAccount(123, "John Doe", 1000);
    createAccount(456, "Jane Doe", 500);
    deposit(123, 200);
    withdraw(456, 50);
    transfer(123, 456, 300);
    viewAccounts();
    viewTransactions();
    return 0;
}