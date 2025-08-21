//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000

typedef struct {
    char name[50];
    int accountNumber;
    double balance;
} Account;

typedef struct {
    int accountNumber;
    char type[10];
    double amount;
    char date[20];
} Transaction;

int numAccounts = 0;
Account accounts[MAX_ACCOUNTS];

int numTransactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void addAccount(char* name, int accountNumber, double balance) {
    strcpy(accounts[numAccounts].name, name);
    accounts[numAccounts].accountNumber = accountNumber;
    accounts[numAccounts].balance = balance;
    numAccounts++;
}

int searchAccount(int accountNumber) {
    for(int i=0; i<numAccounts; i++) {
        if(accounts[i].accountNumber == accountNumber) {
            return i;
        }
    }
    return -1;
}

void addTransaction(int accountNumber, char* type, double amount, char* date) {
    int index = searchAccount(accountNumber);
    if(index!= -1) {
        strcpy(transactions[numTransactions].type, type);
        transactions[numTransactions].accountNumber = accountNumber;
        transactions[numTransactions].amount = amount;
        strcpy(transactions[numTransactions].date, date);
        numTransactions++;
    }
}

void printAccounts() {
    printf("Accounts:\n");
    for(int i=0; i<numAccounts; i++) {
        printf("Name: %s\nAccount Number: %d\nBalance: $%.2f\n", accounts[i].name, accounts[i].accountNumber, accounts[i].balance);
    }
}

void printTransactions() {
    printf("\nTransactions:\n");
    for(int i=0; i<numTransactions; i++) {
        printf("Type: %s\nAccount Number: %d\nAmount: $%.2f\nDate: %s\n", transactions[i].type, transactions[i].accountNumber, transactions[i].amount, transactions[i].date);
    }
}

int main() {
    addAccount("John Doe", 123456, 1000.00);
    addAccount("Jane Smith", 789012, 5000.00);
    addTransaction(123456, "Deposit", 2000.00, "2022-01-01");
    addTransaction(789012, "Withdrawal", 1000.00, "2022-01-02");

    printAccounts();
    printTransactions();

    return 0;
}