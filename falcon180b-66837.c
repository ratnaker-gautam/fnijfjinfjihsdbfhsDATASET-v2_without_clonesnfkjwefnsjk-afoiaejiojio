//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: safe
#include <stdio.h>
#include <stdlib.h>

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
    char description[100];
    double amount;
} Transaction;

int numAccounts = 0;
Account accounts[MAX_ACCOUNTS];

int numTransactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void createAccount(int accountNumber, char* name, double balance) {
    accounts[numAccounts].accountNumber = accountNumber;
    strcpy(accounts[numAccounts].name, name);
    accounts[numAccounts].balance = balance;
    numAccounts++;
}

void deposit(int accountNumber, double amount) {
    for (int i = 0; i < numAccounts; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            accounts[i].balance += amount;
            printf("Deposit of $%.2f made to account %d\n", amount, accountNumber);
            break;
        }
    }
}

void withdraw(int accountNumber, double amount) {
    for (int i = 0; i < numAccounts; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                printf("Withdrawal of $%.2f made from account %d\n", amount, accountNumber);
            } else {
                printf("Insufficient funds in account %d\n", accountNumber);
            }
            break;
        }
    }
}

void transfer(int accountNumberFrom, int accountNumberTo, double amount) {
    for (int i = 0; i < numAccounts; i++) {
        if (accounts[i].accountNumber == accountNumberFrom) {
            for (int j = 0; j < numAccounts; j++) {
                if (accounts[j].accountNumber == accountNumberTo) {
                    if (accounts[i].balance >= amount) {
                        accounts[i].balance -= amount;
                        accounts[j].balance += amount;
                        printf("Transfer of $%.2f made from account %d to account %d\n", amount, accountNumberFrom, accountNumberTo);
                    } else {
                        printf("Insufficient funds in account %d\n", accountNumberFrom);
                    }
                    break;
                }
            }
            break;
        }
    }
}

void viewTransactions(int accountNumber) {
    for (int i = 0; i < numTransactions; i++) {
        if (transactions[i].accountNumberFrom == accountNumber || transactions[i].accountNumberTo == accountNumber) {
            printf("Transaction %d: %s\n", i+1, transactions[i].description);
        }
    }
}

void recordTransaction(int accountNumberFrom, int accountNumberTo, char* description, double amount) {
    transactions[numTransactions].accountNumberFrom = accountNumberFrom;
    transactions[numTransactions].accountNumberTo = accountNumberTo;
    strcpy(transactions[numTransactions].description, description);
    transactions[numTransactions].amount = amount;
    numTransactions++;
}

int main() {
    createAccount(12345, "John Doe", 1000);
    createAccount(67890, "Jane Smith", 500);

    deposit(12345, 200);
    withdraw(67890, 50);
    transfer(12345, 67890, 250);

    viewTransactions(12345);
    viewTransactions(67890);

    return 0;
}