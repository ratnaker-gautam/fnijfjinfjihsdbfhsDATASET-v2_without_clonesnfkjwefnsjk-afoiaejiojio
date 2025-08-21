//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 1000
#define MAX_NAME_LEN 50
#define MAX_TRANSACTIONS 10

typedef struct {
    char name[MAX_NAME_LEN];
    int accountNumber;
    float balance;
} Account;

typedef struct {
    int accountNumber;
    float amount;
    char description[MAX_NAME_LEN];
} Transaction;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_ACCOUNTS][MAX_TRANSACTIONS];
int numAccounts = 0;
int numTransactions = 0;

void createAccount(char* name, int accountNumber) {
    if (numAccounts >= MAX_ACCOUNTS) {
        printf("Error: Max number of accounts reached.\n");
        return;
    }

    strcpy(accounts[numAccounts].name, name);
    accounts[numAccounts].accountNumber = accountNumber;
    accounts[numAccounts].balance = 0.0;

    numAccounts++;
}

void deposit(int accountNumber, float amount, char* description) {
    int index = -1;

    for (int i = 0; i < numAccounts; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Error: Account not found.\n");
        return;
    }

    transactions[index][numTransactions].amount = amount;
    strcpy(transactions[index][numTransactions].description, description);
    accounts[index].balance += amount;

    numTransactions++;
}

void printAccount(int accountNumber) {
    int index = -1;

    for (int i = 0; i < numAccounts; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Error: Account not found.\n");
        return;
    }

    printf("Account %d:\n", accountNumber);
    printf("Name: %s\n", accounts[index].name);
    printf("Balance: %.2f\n", accounts[index].balance);

    for (int j = 0; j < numTransactions; j++) {
        if (accounts[index].accountNumber == transactions[index][j].accountNumber) {
            printf("%s: %.2f\n", transactions[index][j].description, transactions[index][j].amount);
        }
    }
}

int main() {
    createAccount("John Doe", 12345);
    createAccount("Jane Doe", 67890);

    deposit(12345, 1000.0, "Salary");
    deposit(12345, 500.0, "Groceries");

    deposit(67890, 500.0, "Gifts");
    deposit(67890, 1500.0, "Bonus");

    printAccount(12345);
    printAccount(67890);

    return 0;
}