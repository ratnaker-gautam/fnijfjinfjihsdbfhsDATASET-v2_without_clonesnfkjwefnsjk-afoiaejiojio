//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    double balance;
} Account;

typedef struct {
    char description[100];
    Account from;
    Account to;
    double amount;
    time_t timestamp;
} Transaction;

int numAccounts;
Account accounts[MAX_ACCOUNTS];
int numTransactions;
Transaction transactions[MAX_TRANSACTIONS];

void addAccount(char* name, double balance) {
    numAccounts++;
    strcpy(accounts[numAccounts - 1].name, name);
    accounts[numAccounts - 1].balance = balance;
}

void addTransaction(char* description, Account* from, Account* to, double amount) {
    numTransactions++;
    strcpy(transactions[numTransactions - 1].description, description);
    transactions[numTransactions - 1].from = *from;
    transactions[numTransactions - 1].to = *to;
    transactions[numTransactions - 1].amount = amount;
    time(&transactions[numTransactions - 1].timestamp);
}

void printTransactions() {
    for (int i = 0; i < numTransactions; i++) {
        printf("%s | %s -> %s | %.2f | %s\n", transactions[i].description, transactions[i].from.name, transactions[i].to.name, transactions[i].amount, ctime(&transactions[i].timestamp));
    }
}

void printAccounts() {
    for (int i = 0; i < numAccounts; i++) {
        printf("%s | Balance: %.2f\n", accounts[i].name, accounts[i].balance);
    }
}

int main() {
    addAccount("Checking", 1000.00);
    addAccount("Savings", 5000.00);

    addTransaction("Transfer", &accounts[0], &accounts[1], 200.00);
    addTransaction("Deposit", &accounts[0], NULL, 500.00);
    addTransaction("Withdrawal", &accounts[1], NULL, 100.00);

    printTransactions();
    printAccounts();

    return 0;
}