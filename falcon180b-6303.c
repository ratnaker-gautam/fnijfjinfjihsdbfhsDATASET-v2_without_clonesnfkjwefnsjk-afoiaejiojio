//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[50];
    int balance;
} Account;

typedef struct {
    char description[100];
    int amount;
    int type; // 0 for expense, 1 for income
} Transaction;

int numAccounts;
Account accounts[MAX_ACCOUNTS];
int numTransactions;
Transaction transactions[MAX_TRANSACTIONS];

void addAccount(char* name, int balance) {
    strcpy(accounts[numAccounts].name, name);
    accounts[numAccounts].balance = balance;
    numAccounts++;
}

void addTransaction(char* description, int amount, int type) {
    strcpy(transactions[numTransactions].description, description);
    transactions[numTransactions].amount = amount;
    transactions[numTransactions].type = type;
    numTransactions++;
}

void printTransactions(int accountIndex) {
    int i;
    for (i = 0; i < numTransactions; i++) {
        if (transactions[i].type == 0) {
            printf("%s -$%d\n", transactions[i].description, transactions[i].amount);
        } else {
            printf("%s +$%d\n", transactions[i].description, transactions[i].amount);
        }
    }
}

int main() {
    int i;
    char input[100];

    // Initialize accounts
    addAccount("Checking", 1000);
    addAccount("Savings", 5000);
    addAccount("Credit Card", 0);

    // Read transactions from file
    FILE* fp = fopen("transactions.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open transactions file.\n");
        return 1;
    }

    while (fgets(input, 100, fp)!= NULL) {
        char* description = strtok(input, ",");
        int amount = atoi(strtok(NULL, ","));
        int type = atoi(strtok(NULL, ","));
        addTransaction(description, amount, type);
    }

    fclose(fp);

    // Print transactions for each account
    for (i = 0; i < numAccounts; i++) {
        printf("Account: %s\n", accounts[i].name);
        printTransactions(i);
    }

    return 0;
}