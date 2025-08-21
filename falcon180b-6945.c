//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNT_NUMBER 10000
#define MAX_ACCOUNT_NAME 50
#define MAX_ACCOUNT_BALANCE 1000000

typedef struct {
    int accountNumber;
    char accountName[MAX_ACCOUNT_NAME];
    double accountBalance;
} Account;

Account accounts[MAX_ACCOUNT_NUMBER];
int nextAccountNumber = 1;

void createAccount(char *name) {
    Account *account = &accounts[nextAccountNumber];
    strcpy(account->accountName, name);
    account->accountBalance = 0.0;
    nextAccountNumber++;
}

int findAccountNumber(char *name) {
    for (int i = 0; i < nextAccountNumber; i++) {
        if (strcmp(accounts[i].accountName, name) == 0) {
            return i;
        }
    }
    return -1;
}

void deposit(int accountNumber, double amount) {
    if (accountNumber >= 0 && accountNumber < nextAccountNumber) {
        accounts[accountNumber].accountBalance += amount;
    }
}

void withdraw(int accountNumber, double amount) {
    if (accountNumber >= 0 && accountNumber < nextAccountNumber) {
        if (accounts[accountNumber].accountBalance >= amount) {
            accounts[accountNumber].accountBalance -= amount;
        } else {
            printf("Insufficient funds.\n");
        }
    }
}

void printAccounts() {
    printf("Account Number\tName\tBalance\n");
    for (int i = 0; i < nextAccountNumber; i++) {
        printf("%d\t%s\t%.2f\n", accounts[i].accountNumber, accounts[i].accountName, accounts[i].accountBalance);
    }
}

int main() {
    createAccount("John Doe");
    createAccount("Jane Doe");
    deposit(0, 1000.00);
    withdraw(1, 500.00);
    printAccounts();
    return 0;
}